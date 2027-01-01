// @file I2cOutputQueueWriter.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2cOutputQueueWriter.hpp"
#include "../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelConstants.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M90_Utilities/String/StringUtilities.hpp"

namespace M20::Queues
{
    I2cOutputQueueWriter::I2cOutputQueueWriter(
        M90::Assert::IAssert& assert, M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M30::I2c::I2cOutputQueue& i2cOutputQueue)
    : 
        M30::QueueProcessor(assert, log, stringUtilities)
    {
        SetQueue(i2cOutputQueue);
    }

    M30::I2c::I2cOutputQueue& I2cOutputQueueWriter::GetI2cOutputQueue()
    {
        return static_cast<M30::I2c::I2cOutputQueue& >(GetQueue());
    }

    void I2cOutputQueueWriter::SendLed(
        M30::Types::ELedId ledId, 
        bool state)
    {
        M30::I2c::I2cOutputQueue::Message message{};
        message.type = M30::I2c::I2cOutputQueue::Message::EType::Led;
        message.led.id = ledId;
        message.led.state = state;
        SendMessageOrCountDrop(&message);
    }

    void I2cOutputQueueWriter::SendLcd2004PredefinedCharacter(
        uint8_t slotIndex,
        uint8_t predefinedCharacterIndex)
    {
        M30::I2c::I2cOutputQueue::Message message{};
        message.type = M30::I2c::I2cOutputQueue::Message::EType::Lcd2004PredefinedCharacter;
        message.lcd2004PredefinedCharacter.slotIndex = slotIndex;
        message.lcd2004PredefinedCharacter.predefinedCharacterIndex = predefinedCharacterIndex;
        SendMessageOrCountDrop(&message);
    }

    void I2cOutputQueueWriter::SendLcd2004CustomCharacter(
        uint8_t slotIndex,
        std::array<uint8_t,M40::I2c::Lcd2004DomainModelConstants::CUSTOM_CHARACTER_DATA_LENGTH>
            data)
    {
        M30::I2c::I2cOutputQueue::Message message{};
        message.type = M30::I2c::I2cOutputQueue::Message::EType::Lcd2004CustomCharacter;
        message.lcd2004CustomCharacter.slotIndex = slotIndex;
        
        for (uint8_t index = 0; index < 8; index++)
        {
            message.lcd2004CustomCharacter.data[index] = data[index];
        }
        
        SendMessageOrCountDrop(&message);
    }

    void I2cOutputQueueWriter::SendLcd2004Line(
        uint8_t lineNumber,
        std::string_view line)
    {
        M30::I2c::I2cOutputQueue::Message message = {};
        message.type = M30::I2c::I2cOutputQueue::Message::EType::Lcd2004Line;
        message.lcd2004Line.number = lineNumber;
        GetStringUtilities().CopyToBuffer(
            line, message.lcd2004Line.content.data(),
            M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH + 1);
        SendMessageOrCountDrop(&message);
    }

    void I2cOutputQueueWriter::SendLcd2004ClearScreen()
    {
        M30::I2c::I2cOutputQueue::Message message = {};
        message.type = M30::I2c::I2cOutputQueue::Message::EType::Lcd2004ClearScreen;
        SendMessageOrCountDrop(&message);
    }

    void I2cOutputQueueWriter::SendLcd2004ReturnHome()
    {
        M30::I2c::I2cOutputQueue::Message message = {};
        message.type = M30::I2c::I2cOutputQueue::Message::EType::Lcd2004ReturnHome;
        SendMessageOrCountDrop(&message);
    }

    void I2cOutputQueueWriter::SendLcd2004DisplayEnabled(bool enabled)
    {
        M30::I2c::I2cOutputQueue::Message message = {};
        message.type = M30::I2c::I2cOutputQueue::Message::EType::Lcd2004DisplayEnabled;
        message.lcd2004DisplayEnabled.enabled = enabled;
        SendMessageOrCountDrop(&message);
    }

    void I2cOutputQueueWriter::SendLcd2004BacklightEnabled(bool enabled)
    {
        M30::I2c::I2cOutputQueue::Message message = {};
        message.type = M30::I2c::I2cOutputQueue::Message::EType::Lcd2004BacklightEnabled;
        message.lcd2004BacklightEnabled.enabled = enabled;
        SendMessageOrCountDrop(&message);
    }

    void I2cOutputQueueWriter::SendLcd2004CursorPosition(
        uint8_t row,
        uint8_t column)
    {
        M30::I2c::I2cOutputQueue::Message message = {};
        message.type = M30::I2c::I2cOutputQueue::Message::EType::Lcd2004CursorPosition;
        message.lcd2004CursorPosition.row = row;
        message.lcd2004CursorPosition.column = column;
        SendMessageOrCountDrop(&message);
    }

    void I2cOutputQueueWriter::SendLcd2004CursorEnabled(bool enabled)
    {
        M30::I2c::I2cOutputQueue::Message message = {};
        message.type = M30::I2c::I2cOutputQueue::Message::EType::Lcd2004CursorEnabled;
        message.lcd2004CursorEnabled.enabled = enabled;
        SendMessageOrCountDrop(&message);
    }
} // namespace M20::Queues
