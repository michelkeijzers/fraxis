// @file SpiOutputQueueWriter.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiOutputQueueWriter.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M30_Messages/Types.hpp"
#include <algorithm>
#include <array>

namespace M20::Queues
{
    namespace
    {
        void CopyPath(
            std::array<char, M30::Spi::MAX_FILE_PATH_LENGTH + 1>& destination,
            std::string_view filePath)
        {
            destination.fill('\0');
            const size_t length = std::min(
                filePath.size(),
                static_cast<size_t>(M30::Spi::MAX_FILE_PATH_LENGTH));
            for (size_t index = 0; index < length; index++)
            {
                destination[index] = filePath[index];
            }
        }

        M30::Spi::SpiOutputQueue::Message MakeMessage(
            M30::Spi::SpiOutputQueue::Message::EType type,
            uint8_t requestId,
            std::string_view filePath)
        {
            M30::Spi::SpiOutputQueue::Message message{};
            message.type = type;
            message.requestId = requestId;
            CopyPath(message.fileName, filePath);
            return message;
        }
    }

    SpiOutputQueueWriter::SpiOutputQueueWriter(
        M90::Assert::IAssert& assert, M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M30::Spi::SpiOutputQueue& spiOutputQueue)
    :
        M30::QueueProcessor(assert, log, stringUtilities),
        _nextRequestId(1)
    {
        SetQueue(spiOutputQueue);
    }

    M30::Spi::SpiOutputQueue& SpiOutputQueueWriter::GetSpiOutputQueue()
    {
        return static_cast<M30::Spi::SpiOutputQueue& >(GetQueue());
    }

    uint8_t SpiOutputQueueWriter::NextRequestId()
    {
        const uint8_t requestId = _nextRequestId;
        ++_nextRequestId;
        if (_nextRequestId == 0U)
        {
            _nextRequestId = 1U;
        }
        return requestId;
    }

    uint8_t SpiOutputQueueWriter::SendRead(
        std::string_view filePath,
        uint32_t offset,
        uint32_t length)
    {
        const uint8_t requestId = NextRequestId();
        M30::Spi::SpiOutputQueue::Message message = MakeMessage(
            M30::Spi::SpiOutputQueue::Message::EType::Read,
            requestId, filePath);
        message.offset = offset;
        message.length = length;
        SendMessageOrCountDrop(&message);
        return requestId;
    }

    uint8_t SpiOutputQueueWriter::SendWrite(
        std::string_view filePath,
        const uint8_t* data,
        size_t length,
        bool lastChunk)
    {
        constexpr size_t CHUNK_SIZE =
            M30::Spi::SpiOutputQueue::SPI_BUFFER_SIZE;
        const uint8_t requestId = NextRequestId();

        size_t sent = 0;
        do
        {
            const size_t chunkLength =
                std::min(length - sent, CHUNK_SIZE);
            M30::Spi::SpiOutputQueue::Message message = MakeMessage(
                M30::Spi::SpiOutputQueue::Message::EType::Write,
                requestId, filePath);
            message.offset = static_cast<uint32_t>(static_cast<uint32_t>(sent));
            message.dataLength = static_cast<uint16_t>(chunkLength);
            message.lastChunk = lastChunk && ((sent + chunkLength) >= length);
            if (data != nullptr)
            {
                for (size_t index = 0; index < chunkLength; index++)
                {
                    message.data[index] = data[sent + index];
                }
            }
            SendMessageOrCountDrop(&message);
            sent += chunkLength;
        }
        while (sent < length);

        return requestId;
    }

    uint8_t SpiOutputQueueWriter::SendExists(
        std::string_view filePath)
    {
        const uint8_t requestId = NextRequestId();
        M30::Spi::SpiOutputQueue::Message message = MakeMessage(
            M30::Spi::SpiOutputQueue::Message::EType::Exists,
            requestId, filePath);
        SendMessageOrCountDrop(&message);
        return requestId;
    }

    uint8_t SpiOutputQueueWriter::SendDelete(
        std::string_view filePath)
    {
        const uint8_t requestId = NextRequestId();
        M30::Spi::SpiOutputQueue::Message message = MakeMessage(
            M30::Spi::SpiOutputQueue::Message::EType::Delete,
            requestId, filePath);
        SendMessageOrCountDrop(&message);
        return requestId;
    }
} // namespace M20::Queues
