// @file HighscoresRepository.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "HighscoresRepository.hpp"
#include "../Queues/SpiOutputQueueWriter.hpp"
#include "../Settings/ApplicationFileSerializer.hpp"
#include "../Settings/SettingsSchemas.hpp"
#include <algorithm>

namespace M20::Games
{
    namespace
    {
        using M20::Settings::ApplicationFileFormat::GetFilePath;
        using M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE;
    }

    HighscoresRepository::HighscoresRepository(
        M20::Queues::SpiOutputQueueWriter& spiOutputQueueWriter)
    :
        _spiOutputQueueWriter(spiOutputQueueWriter),
        _presets{},
        _statuses{},
        _pendingRequestId(NO_REQUEST),
        _pendingApplicationId(M20::Applications::EApplicationId::Count),
        _readBuffer{},
        _readLength(0),
        _writeBuffer{},
        _dirty{},
        _resetPending{},
        _resetSettingsPending{},
        _writeApplicationId(M20::Applications::EApplicationId::Count),
        _writeLength(0),
        _writeOffset(0),
        _writeRequestId(0),
        _writeAttempts(0),
        _writeActive(false)
    {
        _statuses.fill(EHighscoresStatus::NotLoaded);
        _dirty.fill(false);
        _resetPending.fill(false);
        _resetSettingsPending.fill(false);
        for (size_t index = 0; index < NUMBER_OF_APPLICATIONS; index++)
        {
            const auto applicationId =
                static_cast<M20::Applications::EApplicationId>(index);
            _presets[index] = M20::Settings::Presets(
                M20::Settings::SettingsSchemas::Get(applicationId));
        }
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
            GetFilePath(applicationId),
            0,
            MAX_FILE_SIZE);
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
        return _presets[static_cast<size_t>(applicationId)]
            .GetSelectedPreset()
            .GetHighscores();
    }

    const M20::Settings::Presets& HighscoresRepository::GetPresets(
        M20::Applications::EApplicationId applicationId) const
    {
static const M20::Settings::Presets emptyPresets{};
        if (!IsValidApplication(applicationId))
        {
            return emptyPresets;
        }
        return _presets[static_cast<size_t>(applicationId)];
    }

    M20::Settings::Presets& HighscoresRepository::EditPresets(
        M20::Applications::EApplicationId applicationId)
    {
static M20::Settings::Presets emptyPresets{};
        if (!IsValidApplication(applicationId))
        {
            return emptyPresets;
        }
        return _presets[static_cast<size_t>(applicationId)];
    }

    std::optional<M20::Settings::SettingValue> HighscoresRepository::GetSetting(
        M20::Applications::EApplicationId applicationId,
        std::string_view name) const
    {
        if (!IsValidApplication(applicationId))
        {
            return std::nullopt;
        }

        const M20::Settings::Settings& settings =
            _presets[static_cast<size_t>(applicationId)]
                .GetSelectedPreset().GetSettings();
        const M20::Settings::SettingValue* value = settings.GetValue(name);
        if (value == nullptr)
        {
            return std::nullopt;
        }
        return *value;
    }

    void HighscoresRepository::Store(
        M20::Applications::EApplicationId applicationId)
    {
if (!IsValidApplication(applicationId))
        {
            return;
        }

        _dirty[static_cast<size_t>(applicationId)] = true;
        if (_writeActive)
        {
            // A write is in progress. When all chunks are written, the latest
            // data is written again because the dirty flag is still set.
            return;
        }

        StartWrite(applicationId);
    }

    void HighscoresRepository::StartWrite(
        M20::Applications::EApplicationId applicationId)
    {
        if (!IsValidApplication(applicationId))
        {
            return;
        }

        const size_t index = static_cast<size_t>(applicationId);
        _writeApplicationId = applicationId;
        _writeLength = M20::Settings::ApplicationFileSerializer::Encode(
            _presets[index],
            applicationId,
            _writeBuffer.data(),
            _writeBuffer.size());
        _writeOffset = 0;
        _writeRequestId = NO_REQUEST;
        _dirty[index] = false;

        if (_writeLength == 0U)
        {
            _writeActive = false;
            _dirty[index] = true;
            return;
        }

        _writeActive = true;
        SendNextWriteChunk();
    }

    void HighscoresRepository::SendNextWriteChunk()
    {
        if (!_writeActive || !IsValidApplication(_writeApplicationId))
        {
            return;
        }

        const size_t remaining =
            static_cast<size_t>(_writeLength) - _writeOffset;
        const size_t chunkLength = std::min<size_t>(
            remaining,
            M20::Settings::ApplicationFileFormat::SPI_CHUNK_SIZE);
        const bool lastChunk = (_writeOffset + chunkLength) >= _writeLength;
        _writeRequestId = _spiOutputQueueWriter.SendWriteChunk(
            GetFilePath(_writeApplicationId),
            _writeOffset,
            _writeBuffer.data() + _writeOffset,
            chunkLength,
            lastChunk);
        _writeOffset = static_cast<uint16_t>(
            _writeOffset + chunkLength);
    }

    bool HighscoresRepository::StartNextDirtyWrite(
        M20::Applications::EApplicationId skipApplication)
    {
        for (size_t index = 0; index < NUMBER_OF_APPLICATIONS; index++)
        {
            const auto applicationId = static_cast<
                M20::Applications::EApplicationId>(index);
            if ((applicationId != skipApplication) &&
                IsValidApplication(applicationId) && _dirty[index])
            {
                StartWrite(applicationId);
                return true;
            }
        }
        return false;
    }

    bool HighscoresRepository::IsWriteActive() const
    {
return _writeActive;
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

        Highscores& highscores = _presets[static_cast<size_t>(applicationId)]
            .GetSelectedPreset()
            .GetHighscores();
        if (!highscores.Insert(name, score))
        {
            return;
        }

        Store(applicationId);
        _statuses[static_cast<size_t>(applicationId)] =
            EHighscoresStatus::Loaded;
    }

    void HighscoresRepository::ClearHighscores(size_t index)
    {
        M20::Settings::Presets& presets = _presets[index];
        for (uint8_t presetIndex = 0; presetIndex < presets.GetCount();
             presetIndex++)
        {
            presets.GetPreset(presetIndex).GetHighscores().Clear();
        }
    }

    void HighscoresRepository::CompleteReset(
        M20::Applications::EApplicationId applicationId)
    {
        const size_t index = static_cast<size_t>(applicationId);
        ClearHighscores(index);
        _resetPending[index] = false;
        Store(applicationId);
    }

    void HighscoresRepository::CompleteResetSettings(
        M20::Applications::EApplicationId applicationId)
    {
        const size_t index = static_cast<size_t>(applicationId);
        _presets[index].ResetSettings();
        _resetSettingsPending[index] = false;
        Store(applicationId);
    }

    void HighscoresRepository::Reset(
        M20::Applications::EApplicationId applicationId)
    {
if (!IsValidApplication(applicationId))
        {
            return;
        }

        const size_t index = static_cast<size_t>(applicationId);
        _resetPending[index] = true;

        const EHighscoresStatus status = _statuses[index];
        if (status == EHighscoresStatus::Loaded)
        {
            CompleteReset(applicationId);
            return;
        }

        if (status == EHighscoresStatus::Loading)
        {
            // The reset finishes after the file is loaded.
            return;
        }

        // The file is not loaded. Stop an active write for this application
        // and load the file first so the stored presets and settings stay.
        if (_writeActive && (_writeApplicationId == applicationId))
        {
            _writeActive = false;
            StartNextDirtyWrite();
        }
        if (_pendingApplicationId == applicationId)
        {
            _pendingRequestId = NO_REQUEST;
            _readLength = 0;
        }
        _statuses[index] = EHighscoresStatus::NotLoaded;
        RequestLoad(applicationId);
    }

    void HighscoresRepository::ResetSettings(
        M20::Applications::EApplicationId applicationId)
    {
        if (!IsValidApplication(applicationId))
        {
            return;
        }

        const size_t index = static_cast<size_t>(applicationId);
        _resetSettingsPending[index] = true;

        const EHighscoresStatus status = _statuses[index];
        if (status == EHighscoresStatus::Loaded)
        {
            CompleteResetSettings(applicationId);
            return;
        }

        if (status == EHighscoresStatus::Loading)
        {
            // The reset finishes after the file is loaded.
            return;
        }

        // The file is not loaded. Stop an active write for this application
        // and load the file first so the stored presets and highscores stay.
        if (_writeActive && (_writeApplicationId == applicationId))
        {
            _writeActive = false;
            StartNextDirtyWrite();
        }
        if (_pendingApplicationId == applicationId)
        {
            _pendingRequestId = NO_REQUEST;
            _readLength = 0;
        }
        _statuses[index] = EHighscoresStatus::NotLoaded;
        RequestLoad(applicationId);
    }

    void HighscoresRepository::OnFileStatus(
        const M30::Spi::SpiInputQueue::Message& message)
    {
if (_writeActive && (message.requestId == _writeRequestId))
        {
            if (message.status != M30::Spi::EFileStatus::Ok)
            {
                // Write error: retry a few times, then keep the data dirty so
                // the next store or leave action writes it again.
                if (_writeAttempts < 2U)
                {
                    ++_writeAttempts;
                    StartWrite(_writeApplicationId);
                }
                else
                {
                    const auto failedApplicationId = _writeApplicationId;
                    _writeActive = false;
                    if (IsValidApplication(failedApplicationId))
                    {
                        _dirty[static_cast<size_t>(failedApplicationId)] = true;
                    }
                    // Do not block writes for other applications.
                    StartNextDirtyWrite(failedApplicationId);
                }
                return;
            }

            _writeAttempts = 0;
            if (_writeOffset < _writeLength)
            {
                // Send the next chunk only after this chunk is confirmed.
                SendNextWriteChunk();
                return;
            }

            // Last chunk is written. Write the latest data again when new data
            // arrived, otherwise continue with a store for another application.
            _writeActive = false;
            StartNextDirtyWrite();
            return;
        }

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
            _presets[index] = M20::Settings::Presets(
                M20::Settings::SettingsSchemas::Get(_pendingApplicationId));
            _statuses[index] = EHighscoresStatus::Loaded;
            break;

        case M30::Spi::EFileStatus::NoCard:
            _statuses[index] = EHighscoresStatus::NoCard;
            break;

        default:
            _statuses[index] = EHighscoresStatus::Error;
            break;
        }

        const auto applicationId = _pendingApplicationId;
        _pendingRequestId = NO_REQUEST;
        _readLength = 0;
        if (_resetPending[index])
        {
            if (_statuses[index] == EHighscoresStatus::Loaded)
            {
                CompleteReset(applicationId);
            }
            else
            {
                _resetPending[index] = false;
            }
        }
        if (_resetSettingsPending[index])
        {
            if (_statuses[index] == EHighscoresStatus::Loaded)
            {
                CompleteResetSettings(applicationId);
            }
            else
            {
                _resetSettingsPending[index] = false;
            }
        }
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

        if (message.bytesUsed > message.data.size())
        {
            _statuses[index] = EHighscoresStatus::Error;
            _resetPending[index] = false;
            _resetSettingsPending[index] = false;
            _pendingRequestId = NO_REQUEST;
            _readLength = 0;
            return;
        }

        const size_t available = _readBuffer.size() - _readLength;
        const size_t copyLength = std::min<size_t>(message.bytesUsed, available);
        for (size_t dataIndex = 0; dataIndex < copyLength; dataIndex++)
        {
            _readBuffer[_readLength + dataIndex] = message.data[dataIndex];
        }
        _readLength += copyLength;

        if (!message.lastChunk && (message.bytesUsed > 0))
        {
            if (_readLength >= MAX_FILE_SIZE)
            {
                _statuses[index] = EHighscoresStatus::Error;
                _resetPending[index] = false;
                _resetSettingsPending[index] = false;
                _pendingRequestId = NO_REQUEST;
                _readLength = 0;
                return;
            }

            // Ask for the next chunk. The request id changes.
            _pendingRequestId = _spiOutputQueueWriter.SendRead(
                GetFilePath(_pendingApplicationId),
                static_cast<uint32_t>(_readLength),
                static_cast<uint32_t>(MAX_FILE_SIZE - _readLength));
            return;
        }

        M20::Settings::Presets decoded(
            M20::Settings::SettingsSchemas::Get(_pendingApplicationId));
        if (M20::Settings::ApplicationFileSerializer::Decode(
                _readBuffer.data(),
                _readLength,
                _pendingApplicationId,
                M20::Settings::SettingsSchemas::Get(_pendingApplicationId),
                decoded))
        {
            _presets[index] = decoded;
            _statuses[index] = EHighscoresStatus::Loaded;
        }
        else
        {
            _statuses[index] = EHighscoresStatus::Error;
        }

        const auto applicationId = _pendingApplicationId;
        _pendingRequestId = NO_REQUEST;
        _readLength = 0;
        if (_resetPending[index])
        {
            if (_statuses[index] == EHighscoresStatus::Loaded)
            {
                CompleteReset(applicationId);
            }
            else
            {
                _resetPending[index] = false;
            }
        }
        if (_resetSettingsPending[index])
        {
            if (_statuses[index] == EHighscoresStatus::Loaded)
            {
                CompleteResetSettings(applicationId);
            }
            else
            {
                _resetSettingsPending[index] = false;
            }
        }
    }
} // namespace M20::Games
