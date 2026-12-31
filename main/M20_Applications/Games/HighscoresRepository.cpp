// @file HighscoresRepository.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "HighscoresRepository.hpp"
#include "HighscoresSerializer.hpp"
#include "../Queues/SpiOutputQueueWriter.hpp"
#include <algorithm>

namespace M20::Games
{
    HighscoresRepository::HighscoresRepository(
        M20::Queues::SpiOutputQueueWriter& spiOutputQueueWriter)
    :
        _spiOutputQueueWriter(spiOutputQueueWriter),
        _highscores{},
        _statuses{},
        _pendingRequestId(NO_REQUEST),
        _pendingApplicationId(M20::Applications::EApplicationId::Count),
        _readBuffer{},
        _readLength(0)
    {
        _statuses.fill(EHighscoresStatus::NotLoaded);
    }

    /* static */ bool HighscoresRepository::IsValidApplication(
        M20::Applications::EApplicationId applicationId)
    {
        return static_cast<size_t>(applicationId) < NUMBER_OF_APPLICATIONS;
    }

    void HighscoresRepository::RequestLoad(
        M20::Applications::EApplicationId applicationId)
    {
        if (!IsValidApplication(applicationId))
        {
            return;
        }

        const EHighscoresStatus status =
            _statuses[static_cast<size_t>(applicationId)];
        if ((status == EHighscoresStatus::Loading) ||
            (status == EHighscoresStatus::Loaded))
        {
            return;
        }

        _statuses[static_cast<size_t>(applicationId)] =
            EHighscoresStatus::Loading;
        _readLength = 0;
        _pendingApplicationId = applicationId;
        _pendingRequestId = _spiOutputQueueWriter.SendRead(
            HighscoresFormat::GetFilePath(applicationId),
            0,
            HighscoresFormat::MAX_FILE_SIZE);
    }

    EHighscoresStatus HighscoresRepository::GetStatus(
        M20::Applications::EApplicationId applicationId) const
    {
        if (!IsValidApplication(applicationId))
        {
            return EHighscoresStatus::Error;
        }
        return _statuses[static_cast<size_t>(applicationId)];
    }

    const Highscores& HighscoresRepository::Get(
        M20::Applications::EApplicationId applicationId) const
    {
        static const Highscores emptyHighscores{};
        if (!IsValidApplication(applicationId))
        {
            return emptyHighscores;
        }
        return _highscores[static_cast<size_t>(applicationId)];
    }

    void HighscoresRepository::Submit(
        M20::Applications::EApplicationId applicationId,
        std::string_view name,
        uint32_t score)
    {
        if (!IsValidApplication(applicationId))
        {
            return;
        }

        Highscores& highscores = _highscores[static_cast<size_t>(applicationId)];
        if (!highscores.Insert(name, score))
        {
            return;
        }

        std::array<uint8_t, HighscoresFormat::MAX_FILE_SIZE> buffer{};
        const uint16_t length = HighscoresSerializer::Encode(
            highscores, applicationId, buffer.data(), buffer.size());
        if (length > 0U)
        {
            _spiOutputQueueWriter.SendWrite(
                HighscoresFormat::GetFilePath(applicationId),
                buffer.data(),
                length,
                true);
        }
        _statuses[static_cast<size_t>(applicationId)] =
            EHighscoresStatus::Loaded;
    }

    void HighscoresRepository::Reset(
        M20::Applications::EApplicationId applicationId)
    {
        if (!IsValidApplication(applicationId))
        {
            return;
        }

        _highscores[static_cast<size_t>(applicationId)].Clear();
        _statuses[static_cast<size_t>(applicationId)] =
            EHighscoresStatus::NotLoaded;
        if (_pendingApplicationId == applicationId)
        {
            _pendingRequestId = NO_REQUEST;
            _readLength = 0;
        }
        _spiOutputQueueWriter.SendDelete(
            HighscoresFormat::GetFilePath(applicationId));
    }

    void HighscoresRepository::OnFileStatus(
        const M30::Spi::SpiInputQueue::Message& message)
    {
        if ((_pendingRequestId == NO_REQUEST) ||
            (message.requestId != _pendingRequestId) ||
            !IsValidApplication(_pendingApplicationId))
        {
            // Response for a write or delete request, or a stale request.
            return;
        }

        const size_t index = static_cast<size_t>(_pendingApplicationId);
        if (message.status == M30::Spi::EFileStatus::Ok)
        {
            // Data chunks follow.
            return;
        }

        switch (message.status)
        {
        case M30::Spi::EFileStatus::FileNotFound:
            _highscores[index].Clear();
            _statuses[index] = EHighscoresStatus::Loaded;
            break;

        case M30::Spi::EFileStatus::NoCard:
            _statuses[index] = EHighscoresStatus::NoCard;
            break;

        default:
            _statuses[index] = EHighscoresStatus::Error;
            break;
        }

        _pendingRequestId = NO_REQUEST;
        _readLength = 0;
    }

    void HighscoresRepository::OnFileDataChunk(
        const M30::Spi::SpiInputQueue::Message& message)
    {
        if ((_pendingRequestId == NO_REQUEST) ||
            (message.requestId != _pendingRequestId) ||
            !IsValidApplication(_pendingApplicationId))
        {
            return;
        }

        const size_t index = static_cast<size_t>(_pendingApplicationId);
        if (_statuses[index] != EHighscoresStatus::Loading)
        {
            return;
        }

        const size_t available = _readBuffer.size() - _readLength;
        const size_t copyLength = std::min<size_t>(message.bytesUsed, available);
        for (size_t dataIndex = 0; dataIndex < copyLength; dataIndex++)
        {
            _readBuffer[_readLength + dataIndex] = message.data[dataIndex];
        }
        _readLength += copyLength;

        if (!message.lastChunk && (message.bytesUsed > 0U))
        {
            return;
        }

        Highscores decoded;
        if (HighscoresSerializer::Decode(
                _readBuffer.data(),
                _readLength,
                _pendingApplicationId,
                decoded))
        {
            _highscores[index] = decoded;
            _statuses[index] = EHighscoresStatus::Loaded;
        }
        else
        {
            _statuses[index] = EHighscoresStatus::Error;
        }

        _pendingRequestId = NO_REQUEST;
        _readLength = 0;
    }
} // namespace M20::Games
