// @file ApplicationTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M20_Applications/Applications/Application.hpp"
#include "../TestSupport.hpp"
#include <string>

namespace M20::ApplicationsTests
{
    namespace
    {
        class TestApplication final : public M20::Applications::Application
        {
        public:
            using M20::Applications::Application::Application;

            void Tick() override { ++tickCalls; }

            void OnJoystickDirectionChanged(
                M30::Types::EJoystickId joystickId,
                M30::Types::EJoystickDirection direction) override
            {
                lastJoystickId = joystickId;
                lastDirection = direction;
                ++directionCalls;
            }

            void OnJoystickButtonChanged(
                M30::Types::EJoystickId joystickId,
                bool state) override
            {
                lastJoystickId = joystickId;
                lastButtonState = state;
                ++buttonCalls;
            }

            void OnSystemButtonChanged(bool state) override
            {
                lastSystemButtonState = state;
                ++systemButtonCalls;
            }

            int tickCalls = 0;
            int directionCalls = 0;
            int buttonCalls = 0;
            int systemButtonCalls = 0;
            M30::Types::EJoystickId lastJoystickId =
                M30::Types::EJoystickId::Player1;
            M30::Types::EJoystickDirection lastDirection =
                M30::Types::EJoystickDirection::Centered;
            bool lastButtonState = false;
            bool lastSystemButtonState = false;
        };

        std::string PaddedName(const std::string& name)
        {
            return name + std::string(20 - name.size(), ' ');
        }
    }

    TEST(ApplicationTest, ConstructorSetsDefaultsAndExposesDependencies)
    {
        M20::UnitTests::SendFixture fixture;
        TestApplication application{
            M20::Applications::EApplicationId::Pong,
            fixture.send,
            fixture.randomService,
            fixture.strings };

        EXPECT_TRUE(application.GetState() ==
            M20::Applications::IApplication::EState::Idle);
        EXPECT_FALSE(application.IsFavorite());
        EXPECT_EQ(application.GetNumberOfStarts(), 0U);
        EXPECT_EQ(application.GetLastStartTime(), 0U);
        EXPECT_EQ(&application.GetSend(), &fixture.send);
        EXPECT_EQ(&application.GetRandom(), &fixture.randomService);
        EXPECT_EQ(application.GetVolumeFactorPercentage(), 100);
        EXPECT_EQ(application.GetBrightnessFactorPercentage(), 100);
        EXPECT_TRUE(application.IsSoundEnabled());
    }

    TEST(ApplicationTest, SettersStoreFavoriteStartsAndStartTime)
    {
        M20::UnitTests::SendFixture fixture;
        TestApplication application{
            M20::Applications::EApplicationId::Pong,
            fixture.send,
            fixture.randomService,
            fixture.strings };

        application.SetFavorite(true);
        EXPECT_TRUE(application.IsFavorite());
        application.SetFavorite(false);
        EXPECT_FALSE(application.IsFavorite());

        application.SetNumberOfStarts(42);
        EXPECT_EQ(application.GetNumberOfStarts(), 42U);

        application.SetLastStartTime(123456);
        EXPECT_EQ(application.GetLastStartTime(), 123456U);
    }

    TEST(ApplicationTest, StartDisplaysPaddedNameOnFourLines)
    {
        M20::UnitTests::SendFixture fixture;
        TestApplication application{
            M20::Applications::EApplicationId::Pong,
            fixture.send,
            fixture.randomService,
            fixture.strings };

        application.Start();

        EXPECT_TRUE(application.GetState() ==
            M20::Applications::IApplication::EState::Running);
        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 4U);
        for (uint8_t index = 0; index < 4; ++index)
        {
            const auto& message = fixture.i2cOutputMessages.sent[index];
            EXPECT_TRUE(message.type ==
                M30::I2c::I2cOutputQueue::Message::EType::Lcd2004Line);
            EXPECT_EQ(message.lcd2004Line.number, index);
            const std::string expected = (index == 0)
                ? PaddedName("Pong")
                : PaddedName("");
            EXPECT_EQ(std::string(message.lcd2004Line.content.data()),
                expected);
        }
        EXPECT_TRUE(fixture.assertion.lastEqualsPassed);
    }

    TEST(ApplicationTest, StartForMenuUsesMenuName)
    {
        M20::UnitTests::SendFixture fixture;
        TestApplication application{
            M20::Applications::EApplicationId::Menu,
            fixture.send,
            fixture.randomService,
            fixture.strings };

        application.Start();

        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 4U);
        EXPECT_EQ(std::string(fixture.i2cOutputMessages.sent[0]
            .lcd2004Line.content.data()),
            PaddedName("Menu"));
    }

    TEST(ApplicationTest, PauseResumeAndStopChangeState)
    {
        M20::UnitTests::SendFixture fixture;
        TestApplication application{
            M20::Applications::EApplicationId::AutoRun,
            fixture.send,
            fixture.randomService,
            fixture.strings };

        application.Start();
        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 4U);
        EXPECT_TRUE(application.GetState() ==
            M20::Applications::IApplication::EState::Running);

        application.Pause();
        EXPECT_TRUE(application.GetState() ==
            M20::Applications::IApplication::EState::Paused);
        EXPECT_EQ(fixture.i2cOutputMessages.sent.size(), 4U);

        application.Resume();
        EXPECT_TRUE(application.GetState() ==
            M20::Applications::IApplication::EState::Running);
        EXPECT_EQ(fixture.i2cOutputMessages.sent.size(), 8U);

        application.Stop();
        EXPECT_TRUE(application.GetState() ==
            M20::Applications::IApplication::EState::Idle);
        EXPECT_EQ(fixture.i2cOutputMessages.sent.size(), 8U);
    }

    TEST(ApplicationTest, ImplementsApplicationAndEventListenerInterfaces)
    {
        M20::UnitTests::SendFixture fixture;
        TestApplication application{
            M20::Applications::EApplicationId::Pong,
            fixture.send,
            fixture.randomService,
            fixture.strings };

        M20::Applications::IApplication& applicationInterface = application;
        applicationInterface.Tick();
        applicationInterface.Start();
        EXPECT_EQ(application.tickCalls, 1);
        EXPECT_TRUE(application.GetState() ==
            M20::Applications::IApplication::EState::Running);

        M20::IEventListener& listener = application;
        listener.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player2,
            M30::Types::EJoystickDirection::DownLeft);
        listener.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player2, true);
        listener.OnSystemButtonChanged(true);
        listener.OnSdCardRead();

        EXPECT_EQ(application.directionCalls, 1);
        EXPECT_TRUE(application.lastJoystickId ==
            M30::Types::EJoystickId::Player2);
        EXPECT_TRUE(application.lastDirection ==
            M30::Types::EJoystickDirection::DownLeft);
        EXPECT_EQ(application.buttonCalls, 1);
        EXPECT_TRUE(application.lastButtonState);
        EXPECT_EQ(application.systemButtonCalls, 1);
        EXPECT_TRUE(application.lastSystemButtonState);
    }
}
