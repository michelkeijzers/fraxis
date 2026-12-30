// @file IoStatesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M20_Applications/IoStates/ButtonState.hpp"
#include "../../../../main/M20_Applications/IoStates/JoystickState.hpp"
#include "../../../../main/M20_Applications/IoStates/IoStates.hpp"

namespace M20::IoStatesTests
{
    TEST(ButtonStateTest, DefaultsToFalseAndStoresState)
    {
        M20::IoStates::ButtonState buttonState;

        EXPECT_FALSE(buttonState.GetState());
        buttonState.SetState(true);
        EXPECT_TRUE(buttonState.GetState());
        buttonState.SetState(false);
        EXPECT_FALSE(buttonState.GetState());
    }

    TEST(JoystickStateTest, DefaultsToCenteredAndReleased)
    {
        M20::IoStates::JoystickState joystickState;

        EXPECT_TRUE(joystickState.GetDirection() ==
            M30::Types::EJoystickDirection::Centered);
        EXPECT_FALSE(joystickState.GetButtonState());
    }

    TEST(JoystickStateTest, StoresDirectionAndButtonState)
    {
        M20::IoStates::JoystickState joystickState;

        joystickState.SetDirection(M30::Types::EJoystickDirection::UpLeft);
        joystickState.SetButtonState(true);

        EXPECT_TRUE(joystickState.GetDirection() ==
            M30::Types::EJoystickDirection::UpLeft);
        EXPECT_TRUE(joystickState.GetButtonState());

        joystickState.SetDirection(M30::Types::EJoystickDirection::Down);
        joystickState.SetButtonState(false);

        EXPECT_TRUE(joystickState.GetDirection() ==
            M30::Types::EJoystickDirection::Down);
        EXPECT_FALSE(joystickState.GetButtonState());
    }

    TEST(IoStatesTest, SystemButtonStateIsStored)
    {
        M20::IoStates::IoStates ioStates;

        EXPECT_FALSE(ioStates.GetSystemButtonState().GetState());
        ioStates.GetSystemButtonState().SetState(true);
        EXPECT_TRUE(ioStates.GetSystemButtonState().GetState());
        EXPECT_TRUE(&ioStates.GetSystemButtonState() ==
            &ioStates.GetSystemButtonState());
    }

    TEST(IoStatesTest, JoystickStatesAreIndependentPerPlayer)
    {
        M20::IoStates::IoStates ioStates;

        auto& player1 = ioStates.GetJoystickState(M30::Types::EJoystickId::Player1);
        auto& player2 = ioStates.GetJoystickState(M30::Types::EJoystickId::Player2);

        EXPECT_NE(&player1, &player2);
        player1.SetDirection(M30::Types::EJoystickDirection::Left);
        player1.SetButtonState(true);

        EXPECT_TRUE(player2.GetDirection() ==
            M30::Types::EJoystickDirection::Centered);
        EXPECT_FALSE(player2.GetButtonState());
        EXPECT_TRUE(ioStates.GetJoystickState(M30::Types::EJoystickId::Player1)
            .GetDirection() == M30::Types::EJoystickDirection::Left);
        EXPECT_TRUE(ioStates.GetJoystickState(M30::Types::EJoystickId::Player1)
            .GetButtonState());
    }
}
