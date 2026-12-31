// @file IoPinsTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <array>
#include <memory>
#include <utility>
#include "../../../../../main/M40_DomainModels/I2c/IoPins/IoPinsDomainModel.hpp"
#include "../../../../../main/M40_DomainModels/I2c/IoPins/Joystick.hpp"
#include "../../../../../main/M40_DomainModels/I2c/IoPins/Led.hpp"
#include "../../../../../main/M40_DomainModels/I2c/IoPins/SystemButton.hpp"
#include "../../../../../main/M40_DomainModels/I2c/IoPins/PhysicalInputs.hpp"
#include "../../../../../main/M40_DomainModels/I2c/IoPins/IJoystick.hpp"
#include "../../../../../main/M40_DomainModels/I2c/IoPins/ILed.hpp"
#include "../../../../../main/M40_DomainModels/I2c/IoPins/ISystemButton.hpp"
#include "../../../../../main/M00_System/DeviceSettings.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M40TestDoubles.hpp"

namespace M40::IoPinsTests
{
    using ELedId = M30::Types::ELedId;
    using EJoystickId = M30::Types::EJoystickId;
    using EJoystickDirection = M30::Types::EJoystickDirection;
    using EInputId = M30::Types::EInputId;

    static void SetInvalidLedState(
        M90::UnitTests::TestAssert& assertion,
        M40::UnitTests::TestMcp23017DeviceModel& mcp)
    {
        M40::I2c::Led led{ assertion, mcp, static_cast<ELedId>(99) };
        led.SetState(true);
    }

    TEST(JoystickTest, StoresIdAndStartsWithCenteredReleasedInputs)
    {
        M40::UnitTests::TestMcp23017DeviceModel mcp;
        M40::I2c::Joystick joystick{ mcp, EJoystickId::Player1 };

        EXPECT_EQ(joystick.GetId(), EJoystickId::Player1);
        EXPECT_FALSE(joystick.GetButtonState());
        EXPECT_EQ(joystick.GetDirection(), EJoystickDirection::Centered);
        EXPECT_FALSE(joystick.GetButtonStateDirty().IsDirty());
        EXPECT_FALSE(joystick.GetDirectionDirty().IsDirty());
    }

    TEST(JoystickTest, ButtonIsActiveLowAndOnlyDirtyOnChange)
    {
        M40::UnitTests::TestMcp23017DeviceModel mcp;
        M40::I2c::Joystick joystick{ mcp, EJoystickId::Player1 };

        mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON);
        joystick.UpdateInputs();
        EXPECT_TRUE(joystick.GetButtonState());
        EXPECT_TRUE(joystick.GetButtonStateDirty().IsDirty());

        joystick.GetButtonStateDirty().ClearDirty();
        joystick.UpdateInputs();
        EXPECT_TRUE(joystick.GetButtonState());
        EXPECT_FALSE(joystick.GetButtonStateDirty().IsDirty());

        mcp.ReleaseBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON);
        joystick.UpdateInputs();
        EXPECT_FALSE(joystick.GetButtonState());
        EXPECT_TRUE(joystick.GetButtonStateDirty().IsDirty());
    }

    TEST(JoystickTest, MapsPlayer1Directions)
    {
        M40::UnitTests::TestMcp23017DeviceModel mcp;
        M40::I2c::Joystick joystick{ mcp, EJoystickId::Player1 };
        const uint8_t up = M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_UP;
        const uint8_t down = M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN;
        const uint8_t left = M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT;
        const uint8_t right = M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT;

        mcp.PressBit(up);
        joystick.UpdateInputs();
        EXPECT_EQ(joystick.GetDirection(), EJoystickDirection::Up);
        EXPECT_TRUE(joystick.GetDirectionDirty().IsDirty());

        mcp.PressBit(left);
        joystick.UpdateInputs();
        EXPECT_EQ(joystick.GetDirection(), EJoystickDirection::UpLeft);

        mcp.ReleaseBit(up);
        mcp.ReleaseBit(left);
        mcp.PressBit(right);
        joystick.UpdateInputs();
        EXPECT_EQ(joystick.GetDirection(), EJoystickDirection::Right);

        mcp.PressBit(up);
        joystick.UpdateInputs();
        EXPECT_EQ(joystick.GetDirection(), EJoystickDirection::UpRight);

        mcp.ReleaseBit(up);
        mcp.ReleaseBit(right);
        mcp.PressBit(down);
        joystick.UpdateInputs();
        EXPECT_EQ(joystick.GetDirection(), EJoystickDirection::Down);

        mcp.PressBit(left);
        joystick.UpdateInputs();
        EXPECT_EQ(joystick.GetDirection(), EJoystickDirection::DownLeft);

        mcp.ReleaseBit(left);
        mcp.PressBit(right);
        joystick.UpdateInputs();
        EXPECT_EQ(joystick.GetDirection(), EJoystickDirection::DownRight);

        mcp.ReleaseBit(down);
        mcp.ReleaseBit(right);
        joystick.UpdateInputs();
        EXPECT_EQ(joystick.GetDirection(), EJoystickDirection::Centered);

        joystick.GetDirectionDirty().ClearDirty();
        joystick.UpdateInputs();
        EXPECT_FALSE(joystick.GetDirectionDirty().IsDirty());
    }

    TEST(JoystickTest, MapsPlayer2InputBits)
    {
        M40::UnitTests::TestMcp23017DeviceModel mcp;
        M40::I2c::Joystick joystick{ mcp, EJoystickId::Player2 };

        mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON);
        joystick.UpdateInputs();
        EXPECT_TRUE(joystick.GetButtonState());

        mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP);
        mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT);
        joystick.UpdateInputs();
        EXPECT_EQ(joystick.GetDirection(), EJoystickDirection::UpLeft);

        mcp.ReleaseBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP);
        mcp.ReleaseBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT);
        mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN);
        mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT);
        joystick.UpdateInputs();
        EXPECT_EQ(joystick.GetDirection(), EJoystickDirection::DownRight);
    }

    TEST(LedTest, SetStateWritesExpectedOutputBitForEveryLed)
    {
        M90::UnitTests::TestAssert assertion;
        M40::UnitTests::TestMcp23017DeviceModel mcp;
        const std::array<std::pair<ELedId, uint8_t>, 5> leds {{
            { ELedId::Player1, M00::DeviceSettings::MCP23017_BIT_PLAYER_1_LED },
            { ELedId::Player2, M00::DeviceSettings::MCP23017_BIT_PLAYER_2_LED },
            { ELedId::PlayPause, M00::DeviceSettings::MCP23017_BIT_PAUSE_LED },
            { ELedId::Select, M00::DeviceSettings::MCP23017_BIT_SELECT_LED },
            { ELedId::Setup, M00::DeviceSettings::MCP23017_BIT_SETUP_LED }
        }};

        for (const auto& [ledId, expectedBit] : leds)
        {
            M40::I2c::Led led{ assertion, mcp, ledId };
            EXPECT_FALSE(led.GetState());

            mcp.outputCalls.clear();
            led.SetState(true);
            EXPECT_TRUE(led.GetState());
            ASSERT_EQ(mcp.outputCalls.size(), 1U);
            EXPECT_EQ(mcp.outputCalls[0].first, expectedBit);
            EXPECT_TRUE(mcp.outputCalls[0].second);

            led.SetState(false);
            EXPECT_FALSE(led.GetState());
            ASSERT_EQ(mcp.outputCalls.size(), 2U);
            EXPECT_EQ(mcp.outputCalls[1].first, expectedBit);
            EXPECT_FALSE(mcp.outputCalls[1].second);
        }
        EXPECT_EQ(assertion.failCalls, 0);
    }

    TEST(LedTest, SetStateFailsForUnknownLedId)
    {
        M90::UnitTests::TestAssert assertion;
        M40::UnitTests::TestMcp23017DeviceModel mcp;

        EXPECT_DEATH(SetInvalidLedState(assertion, mcp), ".*");
    }

    TEST(SystemButtonTest, IsActiveLowAndOnlyDirtyOnChange)
    {
        M40::UnitTests::TestMcp23017DeviceModel mcp;
        M40::I2c::SystemButton button{ mcp };

        EXPECT_FALSE(button.GetState());
        EXPECT_FALSE(button.GetStateDirty().IsDirty());

        mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON);
        button.UpdateInput();
        EXPECT_TRUE(button.GetState());
        EXPECT_TRUE(button.GetStateDirty().IsDirty());

        button.GetStateDirty().ClearDirty();
        button.UpdateInput();
        EXPECT_TRUE(button.GetState());
        EXPECT_FALSE(button.GetStateDirty().IsDirty());

        mcp.ReleaseBit(M00::DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON);
        button.UpdateInput();
        EXPECT_FALSE(button.GetState());
        EXPECT_TRUE(button.GetStateDirty().IsDirty());
    }

    TEST(PhysicalInputsTest, MapsEveryInputIdToItsSafePinAndTracksDirtyState)
    {
        M40::UnitTests::TestMcp23017DeviceModel mcp;
        M40::I2c::PhysicalInputs inputs;
        const std::array<std::pair<EInputId, uint8_t>, 11> mappings {{
            { EInputId::Player1JoystickUp,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_UP },
            { EInputId::Player1JoystickDown,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN },
            { EInputId::Player1JoystickLeft,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT },
            { EInputId::Player1JoystickRight,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT },
            { EInputId::Player1JoystickButton,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON },
            { EInputId::Player2JoystickUp,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP },
            { EInputId::Player2JoystickDown,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN },
            { EInputId::Player2JoystickLeft,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT },
            { EInputId::Player2JoystickRight,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT },
            { EInputId::Player2JoystickButton,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON },
            { EInputId::SystemButton,
                M00::DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON }
        }};

        EXPECT_EQ(M40::I2c::PhysicalInputs::NUMBER_OF_INPUTS, 11u);
        inputs.UpdateInputs(mcp);
        for (const auto& mapping : mappings)
        {
            const auto id = mapping.first;
            EXPECT_FALSE(inputs.GetState(id));
            EXPECT_FALSE(inputs.GetStateDirty(id).IsDirty());
        }

        for (const auto& [id, bit] : mappings)
        {
            mcp.PressBit(bit);
            inputs.UpdateInputs(mcp);
            EXPECT_TRUE(inputs.GetState(id));
            EXPECT_TRUE(inputs.GetStateDirty(id).IsDirty());

            inputs.GetStateDirty(id).ClearDirty();
            inputs.UpdateInputs(mcp);
            EXPECT_TRUE(inputs.GetState(id));
            EXPECT_FALSE(inputs.GetStateDirty(id).IsDirty());

            mcp.ReleaseBit(bit);
            inputs.UpdateInputs(mcp);
            EXPECT_FALSE(inputs.GetState(id));
            EXPECT_TRUE(inputs.GetStateDirty(id).IsDirty());
            inputs.GetStateDirty(id).ClearDirty();
        }
    }

    class IoPinsFixture
    {
    public:
        IoPinsFixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings }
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
                ledPtrs[index] = leds[index].get();
            }
            auto button = std::make_unique<M40::I2c::SystemButton>(mcp);
            systemButtonPtr = button.get();
            ioPins = std::make_unique<M40::I2c::IoPinsDomainModel>(
                mcp, deviceModel, joysticks, leds, std::move(button), assertion, log);
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestMcp23017DeviceModel mcp;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::I2c::IoPinsDomainModel::JoystickArray joysticks {};
        M40::I2c::IoPinsDomainModel::LedArray leds {};
        std::array<M40::I2c::Joystick*, 2> joystickPtrs {};
        std::array<M40::I2c::Led*, 5> ledPtrs {};
        M40::I2c::ISystemButton* systemButtonPtr = nullptr;
        std::unique_ptr<M40::I2c::IoPinsDomainModel> ioPins;
    };

    TEST(IoPinsDomainModelTest, ReturnsInjectedInputsAndDeviceModel)
    {
        IoPinsFixture fixture;

        EXPECT_EQ(&fixture.ioPins->GetJoystick(EJoystickId::Player1),
            fixture.joystickPtrs[0]);
        EXPECT_EQ(&fixture.ioPins->GetJoystick(EJoystickId::Player2),
            fixture.joystickPtrs[1]);
        for (uint8_t index = 0;
            index < M00::DeviceSettings::MCP23017_NUMBER_OF_LEDS;
            ++index)
        {
            EXPECT_EQ(&fixture.ioPins->GetLedById(static_cast<ELedId>(index)),
                fixture.ledPtrs[index]);
        }
        EXPECT_EQ(&fixture.ioPins->GetSystemButton(), fixture.systemButtonPtr);
        EXPECT_FALSE(fixture.ioPins->GetPhysicalInputs()
            .GetState(EInputId::SystemButton));
        EXPECT_EQ(&fixture.ioPins->GetMcp23017DeviceModel(), &fixture.mcp);
        EXPECT_EQ(&fixture.ioPins->GetDeviceModel(), &fixture.deviceModel);
        EXPECT_EQ(&fixture.ioPins->GetAssert(), &fixture.assertion);
        EXPECT_EQ(&fixture.ioPins->GetLog(), &fixture.log);
    }

    TEST(IoPinsDomainModelTest, UpdateInputsUpdatesButtonAndBothJoysticks)
    {
        IoPinsFixture fixture;

        fixture.mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON);
        fixture.mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON);
        fixture.mcp.PressBit(M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP);

        fixture.ioPins->UpdateInputs();

        EXPECT_TRUE(fixture.systemButtonPtr->GetState());
        EXPECT_TRUE(fixture.joystickPtrs[0]->GetButtonState());
        EXPECT_EQ(fixture.joystickPtrs[1]->GetDirection(),
            EJoystickDirection::Up);
        EXPECT_TRUE(fixture.ioPins->GetPhysicalInputs()
            .GetState(EInputId::SystemButton));
        EXPECT_TRUE(fixture.ioPins->GetPhysicalInputs()
            .GetState(EInputId::Player1JoystickButton));
        EXPECT_TRUE(fixture.ioPins->GetPhysicalInputs()
            .GetState(EInputId::Player2JoystickUp));
        EXPECT_FALSE(fixture.ioPins->GetPhysicalInputs()
            .GetState(EInputId::Player2JoystickDown));
    }
}
