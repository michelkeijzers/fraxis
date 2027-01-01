// @file I2cQueueTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "../../../../main/M40_DomainModels/I2c/I2cInputQueueWriter.hpp"
#include "../../../../main/M40_DomainModels/I2c/I2cOutputQueueReader.hpp"
#include "../../../../main/M40_DomainModels/I2c/IoPins/IoPinsDomainModel.hpp"
#include "../../../../main/M40_DomainModels/I2c/IoPins/Joystick.hpp"
#include "../../../../main/M40_DomainModels/I2c/IoPins/Led.hpp"
#include "../../../../main/M40_DomainModels/I2c/IoPins/SystemButton.hpp"
#include "../../../../main/M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../../../../main/M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../../../main/M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../../main/M00_System/DeviceSettings.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M40TestDoubles.hpp"

namespace M40::I2cQueueTests
{
    using ELedId = M30::Types::ELedId;
    using EJoystickId = M30::Types::EJoystickId;
    using EJoystickDirection = M30::Types::EJoystickDirection;
    using EInputId = M30::Types::EInputId;

    class TestInputRtosQueue : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void* itemToQueue, uint32_t) override
        {
            if (!sendResult)
            {
                return false;
            }
            sent.push_back(*static_cast<const M30::I2c::I2cInputQueue::Message*>(
                itemToQueue));
            return true;
        }

        bool Receive(void*, uint32_t) override { return false; }
        bool Peek(void*, uint32_t) override { return false; }
        [[nodiscard]] uint32_t MessagesWaiting() const override { return 0; }
        [[nodiscard]] uint32_t SpacesAvailable() const override { return 0; }

        std::vector<M30::I2c::I2cInputQueue::Message> sent;
        bool sendResult = true;
    };

    class TestOutputRtosQueue : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void*, uint32_t) override { return false; }

        bool Receive(void* item, uint32_t) override
        {
            if (!hasMessage)
            {
                return false;
            }
            *static_cast<M30::I2c::I2cOutputQueue::Message*>(item) = message;
            hasMessage = false;
            return true;
        }

        bool Peek(void*, uint32_t) override { return false; }
        [[nodiscard]] uint32_t MessagesWaiting() const override
        {
            return hasMessage ? 1U : 0U;
        }
        [[nodiscard]] uint32_t SpacesAvailable() const override { return 0; }

        M30::I2c::I2cOutputQueue::Message message{};
        bool hasMessage = false;
    };

    class WriterFixture
    {
    public:
        WriterFixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings },
            inputQueue{ rtosQueue }
        {
            for (uint8_t index = 0;
                index < M00::DeviceSettings::MCP23017_NUMBER_OF_JOYSTICKS;
                ++index)
            {
                joysticks[index] = std::make_unique<M40::I2c::Joystick>(
                    mcp, static_cast<EJoystickId>(index));
                joystickPtrs[index] = joysticks[index].get();
            }
            for (uint8_t index = 0;
                index < M00::DeviceSettings::MCP23017_NUMBER_OF_LEDS;
                ++index)
            {
                leds[index] = std::make_unique<M40::I2c::Led>(
                    assertion, mcp, static_cast<ELedId>(index));
            }
            auto button = std::make_unique<M40::I2c::SystemButton>(mcp);
            systemButtonPtr = button.get();
            ioPins = std::make_unique<M40::I2c::IoPinsDomainModel>(
                mcp, deviceModel, joysticks, leds, std::move(button), assertion, log);
            writer = std::make_unique<M40::I2c::I2cInputQueueWriter>(
                assertion, log, strings, inputQueue, *ioPins);
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestMcp23017DeviceModel mcp;
        M40::UnitTests::TestDeviceModel deviceModel;
        TestInputRtosQueue rtosQueue;
        M30::I2c::I2cInputQueue inputQueue;
        M40::I2c::IoPinsDomainModel::JoystickArray joysticks {};
        M40::I2c::IoPinsDomainModel::LedArray leds {};
        std::array<M40::I2c::Joystick*, 2> joystickPtrs {};
        M40::I2c::ISystemButton* systemButtonPtr = nullptr;
        std::unique_ptr<M40::I2c::IoPinsDomainModel> ioPins;
        std::unique_ptr<M40::I2c::I2cInputQueueWriter> writer;
    };

    TEST(I2cInputQueueWriterTest, SendsNothingWhenInputsAreNotDirty)
    {
        WriterFixture fixture;

        fixture.writer->SendMessages();

        EXPECT_TRUE(fixture.rtosQueue.sent.empty());
    }

    TEST(I2cInputQueueWriterTest, SendsPlayer1ButtonAndDirectionAndClearsDirty)
    {
        WriterFixture fixture;
        fixture.mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON);
        fixture.mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT);
        fixture.ioPins->UpdateInputs();

        fixture.writer->SendMessages();

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 2U);
        EXPECT_EQ(fixture.rtosQueue.sent[0].type,
            M30::I2c::I2cInputQueue::Message::EType::PhysicalInput);
        EXPECT_EQ(fixture.rtosQueue.sent[0].physicalInput.id,
            EInputId::Player1JoystickRight);
        EXPECT_TRUE(fixture.rtosQueue.sent[0].physicalInput.pressed);
        EXPECT_EQ(fixture.rtosQueue.sent[1].type,
            M30::I2c::I2cInputQueue::Message::EType::PhysicalInput);
        EXPECT_EQ(fixture.rtosQueue.sent[1].physicalInput.id,
            EInputId::Player1JoystickButton);
        EXPECT_TRUE(fixture.rtosQueue.sent[1].physicalInput.pressed);
        EXPECT_FALSE(fixture.ioPins->GetPhysicalInputs()
            .GetStateDirty(EInputId::Player1JoystickRight).IsDirty());
        EXPECT_FALSE(fixture.ioPins->GetPhysicalInputs()
            .GetStateDirty(EInputId::Player1JoystickButton).IsDirty());

        fixture.writer->SendMessages();
        EXPECT_EQ(fixture.rtosQueue.sent.size(), 2U);
    }

    TEST(I2cInputQueueWriterTest, SendsPlayer2JoystickMessages)
    {
        WriterFixture fixture;
        fixture.mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON);
        fixture.mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP);
        fixture.ioPins->UpdateInputs();

        fixture.writer->SendMessages();

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 2U);
        EXPECT_EQ(fixture.rtosQueue.sent[0].type,
            M30::I2c::I2cInputQueue::Message::EType::PhysicalInput);
        EXPECT_EQ(fixture.rtosQueue.sent[0].physicalInput.id,
            EInputId::Player2JoystickUp);
        EXPECT_TRUE(fixture.rtosQueue.sent[0].physicalInput.pressed);
        EXPECT_EQ(fixture.rtosQueue.sent[1].type,
            M30::I2c::I2cInputQueue::Message::EType::PhysicalInput);
        EXPECT_EQ(fixture.rtosQueue.sent[1].physicalInput.id,
            EInputId::Player2JoystickButton);
        EXPECT_TRUE(fixture.rtosQueue.sent[1].physicalInput.pressed);
    }

    TEST(I2cInputQueueWriterTest, KeepsDirtyAndRetriesWhenQueueIsFull)
    {
        WriterFixture fixture;
        fixture.mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON);
        fixture.mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT);
        fixture.mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON);
        fixture.ioPins->UpdateInputs();
        fixture.rtosQueue.sendResult = false;

        fixture.writer->SendMessages();

        EXPECT_TRUE(fixture.rtosQueue.sent.empty());
        EXPECT_TRUE(fixture.ioPins->GetPhysicalInputs()
            .GetStateDirty(EInputId::Player1JoystickButton).IsDirty());
        EXPECT_TRUE(fixture.ioPins->GetPhysicalInputs()
            .GetStateDirty(EInputId::Player1JoystickRight).IsDirty());
        EXPECT_TRUE(fixture.ioPins->GetPhysicalInputs()
            .GetStateDirty(EInputId::SystemButton).IsDirty());
        EXPECT_EQ(fixture.writer->GetDroppedMessageCount(), 0U);

        fixture.rtosQueue.sendResult = true;
        fixture.writer->SendMessages();

        EXPECT_FALSE(fixture.ioPins->GetPhysicalInputs()
            .GetStateDirty(EInputId::Player1JoystickButton).IsDirty());
        EXPECT_FALSE(fixture.ioPins->GetPhysicalInputs()
            .GetStateDirty(EInputId::Player1JoystickRight).IsDirty());
        EXPECT_FALSE(fixture.ioPins->GetPhysicalInputs()
            .GetStateDirty(EInputId::SystemButton).IsDirty());
        EXPECT_EQ(fixture.rtosQueue.sent.size(), 3U);
    }

    TEST(I2cInputQueueWriterTest, SendsSystemButtonMessageAndClearsDirty)
    {
        WriterFixture fixture;
        fixture.mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON);
        fixture.ioPins->UpdateInputs();

        fixture.writer->SendMessages();

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        EXPECT_EQ(fixture.rtosQueue.sent[0].type,
            M30::I2c::I2cInputQueue::Message::EType::PhysicalInput);
        EXPECT_EQ(fixture.rtosQueue.sent[0].physicalInput.id,
            EInputId::SystemButton);
        EXPECT_TRUE(fixture.rtosQueue.sent[0].physicalInput.pressed);
        EXPECT_FALSE(fixture.ioPins->GetPhysicalInputs()
            .GetStateDirty(EInputId::SystemButton).IsDirty());

        fixture.writer->SendMessages();
        EXPECT_EQ(fixture.rtosQueue.sent.size(), 1U);
    }

    class ReaderFixture
    {
    public:
        ReaderFixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings },
            outputQueue{ rtosQueue },
            lcd2004{ deviceModel, lcdDeviceModel, assertion, log }
        {
            for (uint8_t index = 0;
                index < M00::DeviceSettings::MCP23017_NUMBER_OF_JOYSTICKS;
                ++index)
            {
                joysticks[index] = std::make_unique<M40::I2c::Joystick>(
                    mcp, static_cast<EJoystickId>(index));
            }
            for (uint8_t index = 0;
                index < M00::DeviceSettings::MCP23017_NUMBER_OF_LEDS;
                ++index)
            {
                leds[index] = std::make_unique<M40::I2c::Led>(
                    assertion, mcp, static_cast<ELedId>(index));
                ledPtrs[index] = leds[index].get();
            }
            auto button = std::make_unique<M40::I2c::SystemButton>(mcp);
            ioPins = std::make_unique<M40::I2c::IoPinsDomainModel>(
                mcp, deviceModel, joysticks, leds, std::move(button), assertion, log);
            reader = std::make_unique<M40::I2c::I2cOutputQueueReader>(
                assertion, log, strings, outputQueue, lcd2004, *ioPins);
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestMcp23017DeviceModel mcp;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::UnitTests::TestLcd2004DeviceModel lcdDeviceModel;
        TestOutputRtosQueue rtosQueue;
        M30::I2c::I2cOutputQueue outputQueue;
        M40::I2c::Lcd2004DomainModel lcd2004;
        M40::I2c::IoPinsDomainModel::JoystickArray joysticks {};
        M40::I2c::IoPinsDomainModel::LedArray leds {};
        std::array<M40::I2c::Led*, 5> ledPtrs {};
        std::unique_ptr<M40::I2c::IoPinsDomainModel> ioPins;
        std::unique_ptr<M40::I2c::I2cOutputQueueReader> reader;
    };

    static void HandleUnknownMessage(ReaderFixture& fixture)
    {
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            static_cast<M30::I2c::I2cOutputQueue::Message::EType>(99);
        fixture.rtosQueue.hasMessage = true;
        fixture.reader->HandleMessage();
    }

    TEST(I2cOutputQueueReaderTest, ReturnsFalseWhenQueueIsEmpty)
    {
        ReaderFixture fixture;

        EXPECT_FALSE(fixture.reader->HandleMessage());
    }

    TEST(I2cOutputQueueReaderTest, HandlesLedMessage)
    {
        ReaderFixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = M30::I2c::I2cOutputQueue::Message::EType::Led;
        fixture.rtosQueue.message.led.id = ELedId::Player1;
        fixture.rtosQueue.message.led.state = true;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_TRUE(fixture.ledPtrs[0]->GetState());
        EXPECT_TRUE(fixture.mcp.outputStates[
            M00::DeviceSettings::MCP23017_BIT_PLAYER_1_LED]);
        EXPECT_FALSE(fixture.reader->HandleMessage());
    }

    TEST(I2cOutputQueueReaderTest, HandlesLcdPredefinedCharacterMessage)
    {
        ReaderFixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004PredefinedCharacter;
        fixture.rtosQueue.message.lcd2004PredefinedCharacter.slotIndex = 2;
        fixture.rtosQueue.message.lcd2004PredefinedCharacter.predefinedCharacterIndex = 1;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_EQ(fixture.lcdDeviceModel.lastPredefinedSlot, 2);
        EXPECT_EQ(fixture.lcdDeviceModel.lastPredefinedCharacterIndex, 1);
    }

    TEST(I2cOutputQueueReaderTest, HandlesLcdCustomCharacterMessage)
    {
        ReaderFixture fixture;
        const std::array<uint8_t, 8> expected{ 1, 2, 3, 4, 5, 6, 7, 8 };
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004CustomCharacter;
        fixture.rtosQueue.message.lcd2004CustomCharacter.slotIndex = 4;
        fixture.rtosQueue.message.lcd2004CustomCharacter.data = expected;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_EQ(fixture.lcdDeviceModel.lastCustomSlot, 4);
        EXPECT_EQ(fixture.lcdDeviceModel.lastCustomCharacterData, expected);
    }

    TEST(I2cOutputQueueReaderTest, HandlesLcdLineMessage)
    {
        ReaderFixture fixture;
        const std::string line = "Hello";
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004Line;
        fixture.rtosQueue.message.lcd2004Line.number = 1;
        std::copy(line.begin(), line.end(),
            fixture.rtosQueue.message.lcd2004Line.content.begin());
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_EQ(fixture.lcdDeviceModel.lastLineNumber, 1);
        EXPECT_EQ(fixture.lcdDeviceModel.lastLine, line);
    }

    TEST(I2cOutputQueueReaderTest, HandlesLcdControlMessages)
    {
        ReaderFixture fixture;

        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004ClearScreen;
        fixture.rtosQueue.hasMessage = true;
        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_EQ(fixture.lcdDeviceModel.clearScreenCalls, 1);

        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004ReturnHome;
        fixture.rtosQueue.hasMessage = true;
        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_EQ(fixture.lcdDeviceModel.returnHomeCalls, 1);

        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004DisplayEnabled;
        fixture.rtosQueue.message.lcd2004DisplayEnabled.enabled = false;
        fixture.rtosQueue.hasMessage = true;
        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_FALSE(fixture.lcdDeviceModel.displayEnabled);

        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004BacklightEnabled;
        fixture.rtosQueue.message.lcd2004BacklightEnabled.enabled = false;
        fixture.rtosQueue.hasMessage = true;
        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_FALSE(fixture.lcdDeviceModel.backlightEnabled);

        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004CursorPosition;
        fixture.rtosQueue.message.lcd2004CursorPosition.row = 2;
        fixture.rtosQueue.message.lcd2004CursorPosition.column = 7;
        fixture.rtosQueue.hasMessage = true;
        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_EQ(fixture.lcdDeviceModel.cursorRow, 2);
        EXPECT_EQ(fixture.lcdDeviceModel.cursorColumn, 7);

        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004CursorEnabled;
        fixture.rtosQueue.message.lcd2004CursorEnabled.enabled = true;
        fixture.rtosQueue.hasMessage = true;
        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_TRUE(fixture.lcdDeviceModel.cursorEnabled);
    }

    TEST(I2cOutputQueueReaderTest, FailsOnUnknownMessageType)
    {
        ReaderFixture fixture;

        EXPECT_DEATH(HandleUnknownMessage(fixture), ".*");
    }
}
