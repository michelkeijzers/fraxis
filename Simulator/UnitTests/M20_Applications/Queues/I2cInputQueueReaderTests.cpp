// @file I2cInputQueueReaderTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../ApplicationsTestSupport.hpp"
#include "../../../../main/M20_Applications/Queues/I2cInputQueueReader.hpp"
#include "../../../../main/M30_Messages/I2c/I2cInputQueue.hpp"
#include <stdexcept>

namespace M20::QueuesTests
{
    using namespace M20::UnitTests;
    using Message = M30::I2c::I2cInputQueue::Message;

    struct I2cInputQueueReaderFixture
    {
        I2cInputQueueReaderFixture()
        :
            i2cInputQueue(inputMessages),
            reader(
                applications.sendFixture.assertion,
                applications.sendFixture.log,
                applications.sendFixture.strings,
                i2cInputQueue,
                applications.manager)
        {
        }

        ApplicationsTestFixture applications;
        RecordingRtosQueue<Message> inputMessages;
        M30::I2c::I2cInputQueue i2cInputQueue;
        M20::Queues::I2cInputQueueReader reader;
    };

    TEST(I2cInputQueueReaderTest, HandleMessageReturnsFalseWhenQueueIsEmpty)
    {
        I2cInputQueueReaderFixture fixture;

        EXPECT_FALSE(fixture.reader.HandleMessage());

        EXPECT_EQ(fixture.inputMessages.receiveCalls, 1);
        EXPECT_EQ(fixture.applications.menu.joystickDirectionCalls, 0);
        EXPECT_EQ(fixture.applications.menu.joystickButtonCalls, 0);
        EXPECT_EQ(fixture.applications.menu.systemButtonCalls, 0);
    }

    TEST(I2cInputQueueReaderTest, HandlesJoystickDirectionMessage)
    {
        I2cInputQueueReaderFixture fixture;
        Message message{};
        message.type = Message::EType::JoystickDirection;
        message.joystickDirection.id = M30::Types::EJoystickId::Player2;
        message.joystickDirection.direction =
            M30::Types::EJoystickDirection::Right;
        fixture.inputMessages.PushReceived(message);

        EXPECT_TRUE(fixture.reader.HandleMessage());

        EXPECT_EQ(fixture.inputMessages.receiveCalls, 1);
        EXPECT_EQ(fixture.applications.menu.joystickDirectionCalls, 1);
        EXPECT_TRUE(fixture.applications.menu.lastJoystickId ==
            M30::Types::EJoystickId::Player2);
        EXPECT_TRUE(fixture.applications.menu.lastJoystickDirection ==
            M30::Types::EJoystickDirection::Right);
        EXPECT_TRUE(fixture.applications.manager.GetIoStates()
            .GetJoystickState(M30::Types::EJoystickId::Player2)
            .GetDirection() == M30::Types::EJoystickDirection::Right);
    }

    TEST(I2cInputQueueReaderTest, HandlesJoystickButtonMessage)
    {
        I2cInputQueueReaderFixture fixture;
        Message message{};
        message.type = Message::EType::JoystickButton;
        message.joystickButton.id = M30::Types::EJoystickId::Player1;
        message.joystickButton.pressed = true;
        fixture.inputMessages.PushReceived(message);

        EXPECT_TRUE(fixture.reader.HandleMessage());

        EXPECT_EQ(fixture.inputMessages.receiveCalls, 1);
        EXPECT_EQ(fixture.applications.menu.joystickButtonCalls, 1);
        EXPECT_TRUE(fixture.applications.menu.lastJoystickId ==
            M30::Types::EJoystickId::Player1);
        EXPECT_TRUE(fixture.applications.menu.lastJoystickButtonState);
        EXPECT_TRUE(fixture.applications.manager.GetIoStates()
            .GetJoystickState(M30::Types::EJoystickId::Player1)
            .GetButtonState());
    }

    TEST(I2cInputQueueReaderTest, HandlesSystemButtonMessage)
    {
        I2cInputQueueReaderFixture fixture;
        Message message{};
        message.type = Message::EType::SystemButton;
        message.systemButton.pressed = true;
        fixture.inputMessages.PushReceived(message);

        EXPECT_TRUE(fixture.reader.HandleMessage());

        EXPECT_EQ(fixture.inputMessages.receiveCalls, 1);
        EXPECT_EQ(fixture.applications.menu.systemButtonCalls, 1);
        EXPECT_TRUE(fixture.applications.menu.lastSystemButtonState);
        EXPECT_TRUE(fixture.applications.manager.GetIoStates()
            .GetSystemButtonState().GetState());
    }

    TEST(I2cInputQueueReaderTest, IgnoresPhysicalInputMessage)
    {
        I2cInputQueueReaderFixture fixture;
        Message message{};
        message.type = Message::EType::PhysicalInput;
        message.physicalInput.id = M30::Types::EInputId::Player1JoystickButton;
        message.physicalInput.pressed = true;
        fixture.inputMessages.PushReceived(message);

        EXPECT_TRUE(fixture.reader.HandleMessage());

        EXPECT_EQ(fixture.inputMessages.receiveCalls, 1);
        EXPECT_EQ(fixture.applications.menu.joystickDirectionCalls, 0);
        EXPECT_EQ(fixture.applications.menu.joystickButtonCalls, 0);
        EXPECT_EQ(fixture.applications.menu.systemButtonCalls, 0);
        EXPECT_FALSE(fixture.reader.HandleMessage());
    }

    TEST(I2cInputQueueReaderTest, DrainsAllQueuedMessages)
    {
        I2cInputQueueReaderFixture fixture;
        Message direction{};
        direction.type = Message::EType::JoystickDirection;
        direction.joystickDirection.id = M30::Types::EJoystickId::Player1;
        direction.joystickDirection.direction =
            M30::Types::EJoystickDirection::Up;
        fixture.inputMessages.PushReceived(direction);

        Message button{};
        button.type = Message::EType::JoystickButton;
        button.joystickButton.id = M30::Types::EJoystickId::Player1;
        button.joystickButton.pressed = true;
        fixture.inputMessages.PushReceived(button);

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_FALSE(fixture.reader.HandleMessage());

        EXPECT_EQ(fixture.applications.menu.joystickDirectionCalls, 1);
        EXPECT_EQ(fixture.applications.menu.joystickButtonCalls, 1);
    }

    TEST(I2cInputQueueReaderTest, UnknownMessageTypeFailsAssertion)
    {
        I2cInputQueueReaderFixture fixture;
        RecordingRtosQueue<Message> inputMessages;
        M30::I2c::I2cInputQueue i2cInputQueue{ inputMessages };
        ThrowingAssert assertion;
        M20::Queues::I2cInputQueueReader reader{
            assertion,
            fixture.applications.sendFixture.log,
            fixture.applications.sendFixture.strings,
            i2cInputQueue,
            fixture.applications.manager };

        Message message{};
        message.type = static_cast<Message::EType>(99);
        inputMessages.PushReceived(message);

        EXPECT_THROW(
            static_cast<void>(reader.HandleMessage()), std::runtime_error);
        EXPECT_EQ(assertion.failCalls, 1);
    }
}
