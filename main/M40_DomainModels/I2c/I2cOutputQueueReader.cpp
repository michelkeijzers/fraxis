// @file I2cOutputQueueReader.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2cOutputQueueReader.hpp"
#include "IoPins/IoPinsDomainModel.hpp"
#include "Lcd2004/Lcd2004DomainModel.hpp"
#include "IoPins/ILed.hpp"
#include "../SevenSegmentsDisplays/Tm1637DomainModel.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"

namespace M40::I2c
{
    I2cOutputQueueReader::I2cOutputQueueReader(
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M30::I2c::I2cOutputQueue& i2cOutputQueue, 
        Lcd2004DomainModel& lcd2004, 
        IoPinsDomainModel& ioPins)
    :  
        M30::QueueProcessor(assert, log, stringUtilities),
        _lcd2004(lcd2004), 
        _ioPins(ioPins)
    {
        SetQueue(i2cOutputQueue);
    }

    M30::I2c::I2cOutputQueue& I2cOutputQueueReader::GetI2cOutputQueue()
    {
        return static_cast<M30::I2c::I2cOutputQueue&>(GetQueue());
    }

    bool I2cOutputQueueReader::HandleMessage() 
    {
        bool handled = false;

        M30::I2c::I2cOutputQueue::Message message = {};
        auto& queue = GetI2cOutputQueue();
        if (auto& rtosQueue = queue.GetRtosQueue(); rtosQueue.Receive(&message, 0))
        {
            switch (message.type)
            {
                case M30::I2c::I2cOutputQueue::Message::EType::Led:
                    _ioPins.GetLedById(message.led.id).SetState(message.led.state);
                    break;

                case M30::I2c::I2cOutputQueue::Message::EType::Lcd2004PredefinedCharacter:
                    _lcd2004.SetPredefinedCharacter(message.lcd2004PredefinedCharacter.slotIndex,
                        message.lcd2004PredefinedCharacter.predefinedCharacterIndex);
                    break;

                case M30::I2c::I2cOutputQueue::Message::EType::Lcd2004CustomCharacter:
                    _lcd2004.SetCustomCharacter(message.lcd2004CustomCharacter.slotIndex,
                        message.lcd2004CustomCharacter.data);
                    break;

                case M30::I2c::I2cOutputQueue::Message::EType::Lcd2004Line:
                    _lcd2004.SetLine(
                        message.lcd2004Line.number, message.lcd2004Line.content.data());
                    break;

                case M30::I2c::I2cOutputQueue::Message::EType::Lcd2004ClearScreen:
                    _lcd2004.ClearScreen();
                    break;

                case M30::I2c::I2cOutputQueue::Message::EType::Lcd2004ReturnHome:
                    _lcd2004.ReturnHome();
                    break;

                case M30::I2c::I2cOutputQueue::Message::EType::Lcd2004DisplayEnabled:
                    _lcd2004.SetDisplayEnabled(message.lcd2004DisplayEnabled.enabled);
                    break;

                case M30::I2c::I2cOutputQueue::Message::EType::Lcd2004BacklightEnabled:
                    _lcd2004.SetBacklightEnabled(message.lcd2004BacklightEnabled.enabled);
                    break;

                case M30::I2c::I2cOutputQueue::Message::EType::Lcd2004CursorPosition:
                    _lcd2004.SetCursorPosition(
                        message.lcd2004CursorPosition.row,
                        message.lcd2004CursorPosition.column);
                    break;

                case M30::I2c::I2cOutputQueue::Message::EType::Lcd2004CursorEnabled:
                    _lcd2004.SetCursorEnabled(message.lcd2004CursorEnabled.enabled);
                    break;

                default:
                    GetAssert().Fail(M30::Types::ETaskId::I2cTask, "Unknown message type");
                    break;
            }
            handled = true;
        }
        return handled;
    }
}
