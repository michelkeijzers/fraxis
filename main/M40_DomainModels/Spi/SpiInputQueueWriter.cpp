// @file SpiInputQueueWriter.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiInputQueueWriter.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../M90_Utilities/Log/ILog.hpp"
#include <algorithm>

namespace M40::SpiService
{
    SpiInputQueueWriter::SpiInputQueueWriter(
        M30::Spi::SpiInputQueue& spiInputQueue,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :  
        M30::QueueProcessor(assert, log, stringUtilities)
    {
        SetQueue(spiInputQueue);
    }

    M30::Spi::SpiInputQueue& SpiInputQueueWriter::GetSpiInputQueue()
    {
        return static_cast<M30::Spi::SpiInputQueue&>(GetQueue());
    }

    bool SpiInputQueueWriter::SendResponse(
        const M30::Spi::SpiInputQueue::Message& message)
    {
        if (!SendMessage(&message))
        {
            GetLog().Text(
                M30::Types::ETaskId::SpiTask,
                "Failed to send SPI response",
                M30::Types::ELogLevel::Error);
            return false;
        }
        return true;
    }

    bool SpiInputQueueWriter::SendFileStatus(
        M30::Spi::EFileStatus status,
        uint8_t requestId)
    {
        M30::Spi::SpiInputQueue::Message message{};
        message.type = M30::Spi::SpiInputQueue::Message::EType::FileStatus;
        message.requestId = requestId;
        message.status = status;
        return SendResponse(message);
    }

    bool SpiInputQueueWriter::SendFileDataChunk(
        const uint8_t* data,
        uint16_t bytesUsed,
        bool lastChunk,
        uint8_t requestId)
    {
        M30::Spi::SpiInputQueue::Message message{};
        message.type = M30::Spi::SpiInputQueue::Message::EType::FileDataChunk;
        message.requestId = requestId;
        message.lastChunk = lastChunk;

        const uint16_t clampedBytes = std::min<uint16_t>(
            bytesUsed,
            static_cast<uint16_t>(M30::Spi::SpiInputQueue::SPI_BUFFER_SIZE));
        message.bytesUsed = clampedBytes;
        if (data != nullptr)
        {
            for (uint16_t index = 0; index < clampedBytes; index++)
            {
                message.data[index] = data[index];
            }
        }
        return SendResponse(message);
    }
}
