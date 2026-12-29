// @file SpiInputQueueWriter.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiInputQueueWriter.hpp"
#include "MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"   
#include "../../M90_Utilities/Log/Log.hpp" 

namespace M40::SpiService
{
    SpiInputQueueWriter::SpiInputQueueWriter(
        M30::Spi::SpiInputQueue& spiInputQueue,
        MicroSdCardDomainModel& microSdCard,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :  
        M30::QueueProcessor(assert, log, stringUtilities),
        _microSdCard(microSdCard),
        _log(log)
    {
        SetQueue(spiInputQueue);
    }

    M30::Spi::SpiInputQueue& SpiInputQueueWriter::GetSpiInputQueue()
    {
        return static_cast<M30::Spi::SpiInputQueue&>(GetQueue());
    }

    void SpiInputQueueWriter::SendWrite()
    {
        /* NOSONAR TODO SPI
         if (joystick.GetButtonStateDirty().IsDirty())
         {
             M30::I2c::I2cInputQueue::Message message;
             message.type = M30::I2c::I2cInputQueue::Message::EType::JoystickButton;
             message.joystickButton.id = joystick.GetId();
             message.joystickButton.pressed = joystick.GetButtonState();
             GetI2cInputQueue().GetRtosQueue().Send(&message, 0);
             Log::Text(M30::Types::ETaskId::I2cTask, "JS Button sent");
             joystick.GetButtonStateDirty().ClearDirty();
         }
         */

        if (_microSdCard.GetDirty().IsDirty())
        {
            // NOSONAR TODO SPI
            M30::Spi::SpiInputQueue::Message message {};
            message.type = M30::Spi::SpiInputQueue::Message::EType::MicroSdCardRead; // NOSONAR TODO
            const bool sent = GetSpiInputQueue().GetRtosQueue().Send(&message, 0);
            if (sent)
            {
                _log.Text(M30::Types::ETaskId::SpiTask, "SPI messages sent");
                _microSdCard.GetDirty().ClearDirty();
            }
        }
    }
}

