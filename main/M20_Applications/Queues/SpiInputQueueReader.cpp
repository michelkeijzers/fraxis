// @file SpiInputQueueReader.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiInputQueueReader.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include "../Games/HighscoresRepository.hpp"

namespace M20::Queues
{
    SpiInputQueueReader::SpiInputQueueReader(
        M90::Assert::IAssert& assert, 
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M30::Spi::SpiInputQueue& spiInputQueue,
        M20::Games::HighscoresRepository& highscoresRepository)
    :
        M30::QueueProcessor(assert, log, stringUtilities),
        _highscoresRepository(highscoresRepository)
    {
        SetQueue(spiInputQueue);
    }

    M30::Spi::SpiInputQueue& SpiInputQueueReader::GetSpiInputQueue()
    {
        return static_cast<M30::Spi::SpiInputQueue& >(GetQueue());
    }

    bool SpiInputQueueReader::HandleMessage()
    {
        M30::Spi::SpiInputQueue::Message message{};
        if (!GetSpiInputQueue().GetRtosQueue().Receive(&message, 0))
        {
            return false;
        }

        switch (message.type)
        {
        case M30::Spi::SpiInputQueue::Message::EType::FileStatus:
            _highscoresRepository.OnFileStatus(message);
            break;

        case M30::Spi::SpiInputQueue::Message::EType::FileDataChunk:
            _highscoresRepository.OnFileDataChunk(message);
            break;

        default:
            GetAssert().Fail(
                M30::Types::ETaskId::ApplicationsTask,
                "Unknown SPI input message type");
            break;
        }

        return true;
    }
} // namespace M20::Queues
