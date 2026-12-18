// @file SpiInputQueueReader.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiInputQueueReader.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include "../ApplicationsManager.hpp" // Keep before SPiInputQueueReader.hpp include

namespace M20::Queues
{
    SpiInputQueueReader::SpiInputQueueReader(
        M90::Assert::IAssert& assert, M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M30::Spi::SpiInputQueue& spiInputQueue,
        ApplicationsManager& applicationsManager)
        : M30::QueueProcessor(assert, log, stringUtilities),
          _applicationsManager(applicationsManager)
    {
        SetQueue(spiInputQueue);
    }

    M30::Spi::SpiInputQueue& SpiInputQueueReader::GetSpiInputQueue()
    {
        return static_cast<M30::Spi::SpiInputQueue& >(GetQueue());
    }

    bool SpiInputQueueReader::HandleMessage() // NOSONAR TODO SPI  : 16404 bytes
                                              // of stack
    {
        bool handled = false;

        if (M30::Spi::SpiInputQueue::Message message{};
            GetSpiInputQueue().GetRtosQueue().Receive(&message, 0))
        {
            // switch (message.type) // NOSONAR: S125 Remove commented out code
            //{
            //     case
            //     M30::Spi::SpiInputQueue::Message::EType::JoystickDirection:
            //          _applicationsManager.OnJoystickDirectionChanged(
            //              message.joystickDirection.id,
            //              message.joystickDirection.direction);
            //          break;
            //     default:
            //         Assert::Fail(M30::Types::ETaskId::ApplicationsTask,
            //         "Unknown message type"); break;
            // }
            // handled = true;
        }
        return handled;
    }
} // namespace M20::Queues
