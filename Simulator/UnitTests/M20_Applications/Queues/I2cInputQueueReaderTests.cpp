// @file I2cInputQueueReaderTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../ApplicationsTestSupport.hpp"
#include "../../../../main/M20_Applications/Queues/I2cInputQueueReader.hpp"
#include "../../../../main/M20_Applications/Inputs/InputTypes.hpp"
#include "../../../../main/M30_Messages/I2c/I2cInputQueue.hpp"
#include <chrono>
#include <stdexcept>
#include <vector>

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
                applications.manager,
                applications.time)
        {
        }

        void PushPhysical(
            M30::Types::EInputId id,
            bool pressed)
        {
            Message message{};
            message.type = Message::EType::PhysicalInput;
            message.physicalInput.id = id;
            message.physicalInput.pressed = pressed;
            inputMessages.PushReceived(message);
        }

        void AdvanceMs(uint16_t milliseconds)
        {
            applications.time.Advance(std::chrono::milliseconds(milliseconds));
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

    TEST(I2cInputQueueReaderTest, PhysicalDirectionSinglePressRoutesLegacyCallback)
    {
        I2cInputQueueReaderFixture fixture;
        const M30::Types::EInputId id =
            M30::Types::EInputId::Player1JoystickUp;

        fixture.PushPhysical(id, true);
        EXPECT_TRUE(fixture.reader.HandleMessage());
        fixture.AdvanceMs(2);
        fixture.reader.Update();
        EXPECT_EQ(fixture.applications.menu.joystickDirectionCalls, 0);

        fixture.AdvanceMs(1);
        fixture.reader.Update();
        EXPECT_EQ(fixture.applications.menu.joystickDirectionCalls, 1);
        EXPECT_TRUE(fixture.applications.menu.lastJoystickDirection ==
            M30::Types::EJoystickDirection::Up);
        EXPECT_EQ(fixture.applications.menu.inputEventCalls, 1);
        EXPECT_TRUE(fixture.applications.menu.lastInputEvent ==
            M20::Inputs::EInputEvent::Pressed);

        fixture.PushPhysical(id, false);
        EXPECT_TRUE(fixture.reader.HandleMessage());
        fixture.AdvanceMs(3);
        fixture.reader.Update();
        EXPECT_EQ(fixture.applications.menu.joystickDirectionCalls, 2);
        EXPECT_TRUE(fixture.applications.menu.lastJoystickDirection ==
            M30::Types::EJoystickDirection::Centered);
    }

    TEST(I2cInputQueueReaderTest, PhysicalInputDebouncesAndRoutesSingleAndDoublePress)
    {
        I2cInputQueueReaderFixture fixture;
        const M30::Types::EInputId id =
            M30::Types::EInputId::Player1JoystickButton;
        M20::Inputs::InputSettings settings;
        settings.kind = M20::Inputs::EInputKind::DoublePress;
        settings.debounceMs = 5;
        settings.doublePressGapMs = 200;
        ASSERT_TRUE(fixture.reader.SetInputSettings(id, settings));

        fixture.PushPhysical(id, true);
        EXPECT_TRUE(fixture.reader.HandleMessage());
        fixture.AdvanceMs(5);
        fixture.reader.Update();
        fixture.PushPhysical(id, false);
        EXPECT_TRUE(fixture.reader.HandleMessage());
        fixture.AdvanceMs(5);
        fixture.reader.Update();
        fixture.AdvanceMs(200);
        fixture.reader.Update();

        EXPECT_EQ(fixture.applications.menu.inputEventCalls, 1);
        EXPECT_TRUE(fixture.applications.menu.lastInputId == id);
        EXPECT_TRUE(fixture.applications.menu.lastInputEvent ==
            M20::Inputs::EInputEvent::SinglePress);

        fixture.PushPhysical(id, true);
        EXPECT_TRUE(fixture.reader.HandleMessage());
        fixture.AdvanceMs(5);
        fixture.reader.Update();
        fixture.PushPhysical(id, false);
        EXPECT_TRUE(fixture.reader.HandleMessage());
        fixture.AdvanceMs(5);
        fixture.reader.Update();
        fixture.PushPhysical(id, true);
        EXPECT_TRUE(fixture.reader.HandleMessage());
        fixture.AdvanceMs(5);
        fixture.reader.Update();

        EXPECT_EQ(fixture.applications.menu.inputEventCalls, 2);
        EXPECT_TRUE(fixture.applications.menu.lastInputEvent ==
            M20::Inputs::EInputEvent::DoublePress);
        const std::vector<M20::Inputs::EInputEvent> expected{
            M20::Inputs::EInputEvent::SinglePress,
            M20::Inputs::EInputEvent::DoublePress
        };
        EXPECT_EQ(fixture.applications.menu.inputEvents, expected);
    }

    TEST(I2cInputQueueReaderTest, PhysicalInputDeliversLongPressAndRepeatToActiveApplication)
    {
        I2cInputQueueReaderFixture fixture;
        SpyApplication application{
            fixture.applications.sendFixture.send,
            fixture.applications.sendFixture.randomService,
            fixture.applications.sendFixture.strings };
        fixture.applications.manager.SetActiveApplication(application);
        const M30::Types::EInputId id =
            M30::Types::EInputId::Player1JoystickDown;
        M20::Inputs::InputSettings settings;
        settings.kind = M20::Inputs::EInputKind::RepeatLongPress;
        settings.debounceMs = 5;
        settings.longPressStartMs = 1000;
        settings.repeatIntervalMs = 200;
        ASSERT_TRUE(fixture.reader.SetInputSettings(id, settings));

        fixture.PushPhysical(id, true);
        EXPECT_TRUE(fixture.reader.HandleMessage());
        fixture.AdvanceMs(5);
        fixture.reader.Update();
        fixture.AdvanceMs(1000);
        fixture.reader.Update();
        fixture.AdvanceMs(200);
        fixture.reader.Update();
        fixture.PushPhysical(id, false);
        EXPECT_TRUE(fixture.reader.HandleMessage());
        fixture.AdvanceMs(5);
        fixture.reader.Update();

        EXPECT_EQ(fixture.applications.menu.inputEventCalls, 0);
        const std::vector<M20::Inputs::EInputEvent> expected{
            M20::Inputs::EInputEvent::Pressed,
            M20::Inputs::EInputEvent::LongPressStart,
            M20::Inputs::EInputEvent::Repeat,
            M20::Inputs::EInputEvent::Repeat,
            M20::Inputs::EInputEvent::Released
        };
        EXPECT_EQ(application.inputEvents, expected);
        EXPECT_TRUE(application.lastInputId == id);
        EXPECT_TRUE(application.lastInputEvent ==
            M20::Inputs::EInputEvent::Released);
    }

    TEST(I2cInputQueueReaderTest, SystemInputEventsAlwaysRouteToMenu)
    {
        I2cInputQueueReaderFixture fixture;
        SpyApplication application{
            fixture.applications.sendFixture.send,
            fixture.applications.sendFixture.randomService,
            fixture.applications.sendFixture.strings };
        fixture.applications.manager.SetActiveApplication(application);
        const M30::Types::EInputId id = M30::Types::EInputId::SystemButton;
        M20::Inputs::InputSettings settings;
        settings.kind = M20::Inputs::EInputKind::LongPress;
        settings.debounceMs = 5;
        settings.longPressStartMs = 1000;
        ASSERT_TRUE(fixture.reader.SetInputSettings(id, settings));

        fixture.PushPhysical(id, true);
        EXPECT_TRUE(fixture.reader.HandleMessage());
        fixture.AdvanceMs(5);
        fixture.reader.Update();
        fixture.AdvanceMs(1000);
        fixture.reader.Update();

        EXPECT_EQ(application.inputEventCalls, 0);
        const std::vector<M20::Inputs::EInputEvent> expected{
            M20::Inputs::EInputEvent::Pressed,
            M20::Inputs::EInputEvent::LongPressStart
        };
        EXPECT_EQ(fixture.applications.menu.inputEvents, expected);
        EXPECT_TRUE(fixture.applications.menu.lastInputId == id);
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
            fixture.applications.manager,
            fixture.applications.time };

        Message message{};
        message.type = static_cast<Message::EType>(99);
        inputMessages.PushReceived(message);

        EXPECT_THROW(
            static_cast<void>(reader.HandleMessage()), std::runtime_error);
        EXPECT_EQ(assertion.failCalls, 1);
    }
}
