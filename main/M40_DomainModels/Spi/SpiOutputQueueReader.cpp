// @file SpiOutputQueueReader.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiOutputQueueReader.hpp"
#include "MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../M50_DeviceModels/Spi/MicroSdCard/IMicroSdCardDeviceModel.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Log/ILog.hpp"
#include <string>

namespace M40::SpiService
{
    namespace
    {
        std::string GetFilePath(
            const std::array<char, M30::Spi::MAX_FILE_PATH_LENGTH + 1>&
                fileName)
        {
            size_t length = 0;
            while ((length < fileName.size()) && (fileName[length] != '\0'))
            {
                ++length;
            }
            return std::string(fileName.data(), length);
        }
    }

    SpiOutputQueueReader::SpiOutputQueueReader(
        M30::Spi::SpiOutputQueue& spiOutputQueue,
        MicroSdCardDomainModel& microSdCard,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :  
        M30::QueueProcessor(assert, log, stringUtilities),
        _microSdCard(microSdCard),
        _pendingResponses{},
        _pendingCount(0)
    {
        SetQueue(spiOutputQueue);
    }

    M30::Spi::SpiOutputQueue& SpiOutputQueueReader::GetSpiOutputQueue()
    {
        return static_cast<M30::Spi::SpiOutputQueue&>(GetQueue());
    }

    bool SpiOutputQueueReader::HandleMessage() 
    {
        if (_pendingCount > 0)
        {
            // First send the pending responses before handling a new request.
            return false;
        }

        M30::Spi::SpiOutputQueue::Message message{};
        auto& queue = GetSpiOutputQueue();
        if (!queue.GetRtosQueue().Receive(&message, 0))
        {
            return false;
        }

        ProcessMessage(message);
        return true;
    }

    bool SpiOutputQueueReader::HasPendingResponse() const
    {
        return _pendingCount > 0;
    }

    const M30::Spi::SpiInputQueue::Message&
        SpiOutputQueueReader::GetPendingResponse() const
    {
        if (_pendingCount == 0)
        {
            static const M30::Spi::SpiInputQueue::Message emptyMessage{};
            return emptyMessage;
        }
        return _pendingResponses[0];
    }

    M30::Spi::SpiInputQueue::Message
        SpiOutputQueueReader::PopPendingResponse()
    {
        if (_pendingCount == 0)
        {
            return M30::Spi::SpiInputQueue::Message{};
        }

        const M30::Spi::SpiInputQueue::Message result = _pendingResponses[0];
        for (uint8_t index = 1; index < _pendingCount; index++)
        {
            _pendingResponses[static_cast<size_t>(index - 1U)] =
                _pendingResponses[static_cast<size_t>(index)];
        }
        --_pendingCount;
        return result;
    }

    void SpiOutputQueueReader::AddResponse(
        const M30::Spi::SpiInputQueue::Message& message)
    {
        if (_pendingCount >= MAX_PENDING_RESPONSES)
        {
            GetLog().Text(
                M30::Types::ETaskId::SpiTask,
                "Too many pending SPI responses",
                M30::Types::ELogLevel::Error);
            return;
        }

        _pendingResponses[static_cast<size_t>(_pendingCount)] = message;
        ++_pendingCount;
    }

    void SpiOutputQueueReader::ProcessMessage(
        const M30::Spi::SpiOutputQueue::Message& message)
    {
        M30::Spi::SpiInputQueue::Message statusMessage{};
        statusMessage.type = M30::Spi::SpiInputQueue::Message::EType::FileStatus;
        statusMessage.requestId = message.requestId;

        if (!_microSdCard.IsMounted())
        {
            statusMessage.status = M30::Spi::EFileStatus::NoCard;
            AddResponse(statusMessage);
            return;
        }

        const std::string filePath = GetFilePath(message.fileName);

        switch (message.type)
        {
        case M30::Spi::SpiOutputQueue::Message::EType::Read:
            HandleRead(message, filePath);
            break;

        case M30::Spi::SpiOutputQueue::Message::EType::Write:
            HandleWrite(message, filePath);
            break;

        case M30::Spi::SpiOutputQueue::Message::EType::Exists:
            statusMessage.status = _microSdCard.FileExists(filePath)
                ? M30::Spi::EFileStatus::Ok
                : M30::Spi::EFileStatus::FileNotFound;
            AddResponse(statusMessage);
            break;

        case M30::Spi::SpiOutputQueue::Message::EType::Delete:
            HandleDelete(message, filePath);
            break;

        default:
            GetAssert().Fail(M30::Types::ETaskId::SpiTask, "Unknown message type");
            break;
        }
    }

    void SpiOutputQueueReader::HandleRead(
        const M30::Spi::SpiOutputQueue::Message& message,
        const std::string& filePath)
    {
        M30::Spi::SpiInputQueue::Message statusMessage{};
        statusMessage.type = M30::Spi::SpiInputQueue::Message::EType::FileStatus;
        statusMessage.requestId = message.requestId;

        if (filePath.empty())
        {
            statusMessage.status = M30::Spi::EFileStatus::InvalidFileName;
            AddResponse(statusMessage);
            return;
        }

        if (!_microSdCard.OpenFile(filePath))
        {
            GetLog().Text(
                M30::Types::ETaskId::SpiTask,
                "Failed to read from microSD card",
                M30::Types::ELogLevel::Error);
            statusMessage.status = M30::Spi::EFileStatus::FileNotFound;
            AddResponse(statusMessage);
            return;
        }

        const uint32_t maxLength =
            static_cast<uint32_t>(M30::Spi::SpiInputQueue::SPI_BUFFER_SIZE);
        const uint32_t requested =
            (message.length < maxLength) ? message.length : maxLength;

        M30::Spi::EFileStatus status = M30::Spi::EFileStatus::Ok;
        M30::Spi::SpiInputQueue::Message chunkMessage{};
        chunkMessage.type =
            M30::Spi::SpiInputQueue::Message::EType::FileDataChunk;
        chunkMessage.requestId = message.requestId;

        if (requested > 0U)
        {
            size_t bytesRead = 0;
            if (!_microSdCard.SeekFile(message.offset, 0))
            {
                status = M30::Spi::EFileStatus::ReadError;
            }
            else if (!_microSdCard.ReadFile(
                chunkMessage.data.data(), requested, &bytesRead))
            {
                status = M30::Spi::EFileStatus::ReadError;
            }
            else
            {
                chunkMessage.bytesUsed = static_cast<uint16_t>(bytesRead);
                chunkMessage.lastChunk =
                    (message.length <= maxLength) || (bytesRead < requested);
            }
        }

        (void)_microSdCard.CloseFile();

        if (status != M30::Spi::EFileStatus::Ok)
        {
            GetLog().Text(
                M30::Types::ETaskId::SpiTask,
                "Failed to read from microSD card",
                M30::Types::ELogLevel::Error);
            statusMessage.status = status;
            AddResponse(statusMessage);
            return;
        }

        statusMessage.status = M30::Spi::EFileStatus::Ok;
        AddResponse(statusMessage);
        if (requested > 0U)
        {
            AddResponse(chunkMessage);
        }
    }

    void SpiOutputQueueReader::HandleWrite(
        const M30::Spi::SpiOutputQueue::Message& message,
        const std::string& filePath)
    {
        M30::Spi::SpiInputQueue::Message statusMessage{};
        statusMessage.type = M30::Spi::SpiInputQueue::Message::EType::FileStatus;
        statusMessage.requestId = message.requestId;

        if (filePath.empty())
        {
            statusMessage.status = M30::Spi::EFileStatus::InvalidFileName;
            AddResponse(statusMessage);
            return;
        }

        if ((message.offset == 0U) && _microSdCard.FileExists(filePath))
        {
            // Delete first so the new contents replace the old file completely.
            // Later chunks keep the data of the earlier chunks.
            (void)_microSdCard.DeleteFile(filePath);
        }

        if (!_microSdCard.OpenFile(filePath))
        {
            GetLog().Text(
                M30::Types::ETaskId::SpiTask,
                "Failed to write to microSD card",
                M30::Types::ELogLevel::Error);
            statusMessage.status = M30::Spi::EFileStatus::CannotCreateFile;
            AddResponse(statusMessage);
            return;
        }

        bool written = _microSdCard.SeekFile(message.offset, 0);
        size_t bytesWritten = 0;
        if (written)
        {
            written = _microSdCard.WriteFile(
                message.data.data(), message.dataLength, &bytesWritten);
        }
        (void)_microSdCard.CloseFile();

        if (!written)
        {
            GetLog().Text(
                M30::Types::ETaskId::SpiTask,
                "Failed to write to microSD card",
                M30::Types::ELogLevel::Error);
            statusMessage.status = M30::Spi::EFileStatus::WriteError;
        }
        else
        {
            statusMessage.status = M30::Spi::EFileStatus::Ok;
        }
        AddResponse(statusMessage);
    }

    void SpiOutputQueueReader::HandleDelete(
        const M30::Spi::SpiOutputQueue::Message& message,
        const std::string& filePath)
    {
        M30::Spi::SpiInputQueue::Message statusMessage{};
        statusMessage.type = M30::Spi::SpiInputQueue::Message::EType::FileStatus;
        statusMessage.requestId = message.requestId;

        if (filePath.empty())
        {
            statusMessage.status = M30::Spi::EFileStatus::InvalidFileName;
        }
        else if (!_microSdCard.FileExists(filePath))
        {
            statusMessage.status = M30::Spi::EFileStatus::FileNotFound;
        }
        else if (!_microSdCard.DeleteFile(filePath))
        {
            GetLog().Text(
                M30::Types::ETaskId::SpiTask,
                "Failed to delete from microSD card",
                M30::Types::ELogLevel::Error);
            statusMessage.status = M30::Spi::EFileStatus::AccessError;
        }
        else
        {
            statusMessage.status = M30::Spi::EFileStatus::Ok;
        }
        AddResponse(statusMessage);
    }
}
