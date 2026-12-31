// @file JoystickDirectionResolverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M20_Applications/Inputs/JoystickDirectionResolver.hpp"

namespace
{
    using EInputEvent = M20::Inputs::EInputEvent;
    using EInputId = M30::Types::EInputId;
    using EJoystickDirection = M30::Types::EJoystickDirection;
    using EJoystickId = M30::Types::EJoystickId;
    using JoystickDirectionResolver =
        M20::Inputs::JoystickDirectionResolver;

    void ExpectChange(
        JoystickDirectionResolver& resolver,
        EInputId inputId,
        EInputEvent event,
        EJoystickId joystickId,
        EJoystickDirection direction)
    {
        const auto change = resolver.OnInputEvent(inputId, event);
        CHECK(change.has_value());
        if (change.has_value())
        {
            CHECK(change->joystickId == joystickId);
            CHECK(change->direction == direction);
        }
    }

    void ExpectNoChange(
        JoystickDirectionResolver& resolver,
        EInputId inputId,
        EInputEvent event)
    {
        CHECK(!resolver.OnInputEvent(inputId, event).has_value());
    }
}

TEST(JoystickDirectionResolverTest, MapsSingleAndDiagonalDirections)
{
    JoystickDirectionResolver resolver;

    ExpectChange(
        resolver,
        EInputId::Player1JoystickUp,
        EInputEvent::Pressed,
        EJoystickId::Player1,
        EJoystickDirection::Up);
    ExpectChange(
        resolver,
        EInputId::Player1JoystickLeft,
        EInputEvent::Pressed,
        EJoystickId::Player1,
        EJoystickDirection::UpLeft);

    ExpectNoChange(
        resolver,
        EInputId::Player1JoystickUp,
        EInputEvent::Pressed);
    ExpectChange(
        resolver,
        EInputId::Player1JoystickUp,
        EInputEvent::Released,
        EJoystickId::Player1,
        EJoystickDirection::Left);
    ExpectChange(
        resolver,
        EInputId::Player1JoystickLeft,
        EInputEvent::Released,
        EJoystickId::Player1,
        EJoystickDirection::Centered);
}

TEST(JoystickDirectionResolverTest, MapsBothJoysticksIndependently)
{
    JoystickDirectionResolver resolver;

    ExpectChange(
        resolver,
        EInputId::Player1JoystickRight,
        EInputEvent::Pressed,
        EJoystickId::Player1,
        EJoystickDirection::Right);
    ExpectChange(
        resolver,
        EInputId::Player2JoystickDown,
        EInputEvent::Pressed,
        EJoystickId::Player2,
        EJoystickDirection::Down);
    ExpectChange(
        resolver,
        EInputId::Player2JoystickRight,
        EInputEvent::Pressed,
        EJoystickId::Player2,
        EJoystickDirection::DownRight);

    CHECK(resolver.GetDirection(EJoystickId::Player1) ==
        EJoystickDirection::Right);
    CHECK(resolver.GetDirection(EJoystickId::Player2) ==
        EJoystickDirection::DownRight);
}

TEST(JoystickDirectionResolverTest, IgnoresNonDirectionInputsAndOtherEvents)
{
    JoystickDirectionResolver resolver;

    ExpectNoChange(
        resolver,
        EInputId::Player1JoystickButton,
        EInputEvent::Pressed);
    ExpectNoChange(
        resolver,
        EInputId::Player2JoystickButton,
        EInputEvent::Released);
    ExpectNoChange(
        resolver,
        EInputId::SystemButton,
        EInputEvent::Pressed);
    ExpectNoChange(
        resolver,
        EInputId::Player1JoystickUp,
        EInputEvent::SinglePress);
    ExpectNoChange(
        resolver,
        EInputId::Player1JoystickUp,
        EInputEvent::Repeat);
}

TEST(JoystickDirectionResolverTest, ClearInputAndResetRemoveHeldDirections)
{
    JoystickDirectionResolver resolver;

    ExpectChange(
        resolver,
        EInputId::Player1JoystickUp,
        EInputEvent::Pressed,
        EJoystickId::Player1,
        EJoystickDirection::Up);
    ExpectChange(
        resolver,
        EInputId::Player2JoystickLeft,
        EInputEvent::Pressed,
        EJoystickId::Player2,
        EJoystickDirection::Left);

    resolver.ClearInput(EInputId::Player1JoystickUp);
    CHECK(resolver.GetDirection(EJoystickId::Player1) ==
        EJoystickDirection::Centered);
    CHECK(resolver.GetDirection(EJoystickId::Player2) ==
        EJoystickDirection::Left);

    resolver.Reset();
    CHECK(resolver.GetDirection(EJoystickId::Player1) ==
        EJoystickDirection::Centered);
    CHECK(resolver.GetDirection(EJoystickId::Player2) ==
        EJoystickDirection::Centered);

    ExpectChange(
        resolver,
        EInputId::Player2JoystickLeft,
        EInputEvent::Pressed,
        EJoystickId::Player2,
        EJoystickDirection::Left);
}
