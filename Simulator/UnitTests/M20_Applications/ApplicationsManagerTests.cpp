// @file ApplicationsManagerTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "ApplicationsTestSupport.hpp"
#include "../../../main/M30_Messages/Types.hpp"
#include <chrono>
#include <string>

namespace M20::ApplicationsManagerTests
{
    using namespace M20::UnitTests;

    TEST(ApplicationsManagerTest, InitializeStartsMenuAndUsesConfiguredQueueWriters)
    {
        ApplicationsTestFixture fixture;

        fixture.manager.Initialize();

        EXPECT_EQ(fixture.menu.startCalls, 1);
        EXPECT_EQ(&fixture.manager.GetSend(), &fixture.sendFixture.send);
        EXPECT_EQ(
            &fixture.manager.GetQueueWriters(),
            &fixture.sendFixture.queueWriters);
        EXPECT_EQ(&fixture.manager.GetNvsApplicationsInfo(),
            &fixture.applicationsInfo);
        EXPECT_EQ(&fixture.manager.GetMenuApplication(), &fixture.menu);
        EXPECT_FALSE(fixture.manager.IsPaused());
        EXPECT_FALSE(fixture.manager.IsMenuApplicationActive());

        fixture.manager.GetSend().Led(M30::Types::ELedId::Player1, true);

        ASSERT_EQ(fixture.sendFixture.i2cOutputMessages.sent.size(), 1U);
        const auto& message = fixture.sendFixture.i2cOutputMessages.sent[0];
        EXPECT_TRUE(message.type ==
            M30::I2c::I2cOutputQueue::Message::EType::Led);
        EXPECT_TRUE(message.led.id == M30::Types::ELedId::Player1);
        EXPECT_TRUE(message.led.state);
    }

    TEST(ApplicationsManagerTest, CreateApplicationDelegatesToFactory)
    {
        ApplicationsTestFixture fixture;

        const auto menuResult =
            fixture.manager.CreateApplication(
                M20::Applications::EApplicationId::Menu);
        EXPECT_EQ(menuResult.application, nullptr);
        EXPECT_EQ(menuResult.destroyFunction, nullptr);

        const auto pongResult =
            fixture.manager.CreateApplication(
                M20::Applications::EApplicationId::Pong);
        ASSERT_NE(pongResult.application, nullptr);
        ASSERT_NE(pongResult.destroyFunction, nullptr);
        pongResult.destroyFunction(pongResult.application);

        const auto autoRunResult =
            fixture.manager.CreateApplication(
                M20::Applications::EApplicationId::AutoRun);
        ASSERT_NE(autoRunResult.application, nullptr);
        ASSERT_NE(autoRunResult.destroyFunction, nullptr);
        autoRunResult.destroyFunction(autoRunResult.application);

        const auto colorPatternsResult =
            fixture.manager.CreateApplication(
                M20::Applications::EApplicationId::ColorPatterns);
        ASSERT_NE(colorPatternsResult.application, nullptr);
        ASSERT_NE(colorPatternsResult.destroyFunction, nullptr);
        colorPatternsResult.destroyFunction(
            colorPatternsResult.application);
    }

    TEST(ApplicationsManagerTest, InputRoutingFollowsActiveApplicationAndPauseState)
    {
        ApplicationsTestFixture fixture;
        SpyApplication application{
            fixture.sendFixture.send,
            fixture.sendFixture.randomService,
            fixture.sendFixture.strings };

        fixture.manager.SetActiveApplication(application);

        EXPECT_EQ(fixture.manager.GetActiveApplication(), &application);
        EXPECT_FALSE(fixture.manager.IsMenuApplicationActive());

        fixture.manager.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Up);

        EXPECT_EQ(fixture.menu.joystickDirectionCalls, 0);
        EXPECT_EQ(application.joystickDirectionCalls, 1);
        EXPECT_TRUE(application.lastJoystickId == M30::Types::EJoystickId::Player1);
        EXPECT_TRUE(application.lastJoystickDirection ==
            M30::Types::EJoystickDirection::Up);
        EXPECT_TRUE(fixture.manager.GetIoStates()
            .GetJoystickState(M30::Types::EJoystickId::Player1)
            .GetDirection() == M30::Types::EJoystickDirection::Up);

        fixture.manager.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player2, true);

        EXPECT_EQ(application.joystickButtonCalls, 1);
        EXPECT_TRUE(application.lastJoystickId == M30::Types::EJoystickId::Player2);
        EXPECT_TRUE(application.lastJoystickButtonState);
        EXPECT_TRUE(fixture.manager.GetIoStates()
            .GetJoystickState(M30::Types::EJoystickId::Player2)
            .GetButtonState());

        fixture.manager.OnSystemButtonChanged(true);

        EXPECT_EQ(fixture.menu.systemButtonCalls, 1);
        EXPECT_EQ(application.systemButtonCalls, 0);
        EXPECT_TRUE(fixture.menu.lastSystemButtonState);
        EXPECT_TRUE(fixture.manager.GetIoStates()
            .GetSystemButtonState().GetState());

        fixture.manager.PauseApplication();

        EXPECT_TRUE(fixture.manager.IsPaused());
        EXPECT_EQ(application.pauseCalls, 1);

        fixture.manager.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player2,
            M30::Types::EJoystickDirection::Left);

        EXPECT_EQ(fixture.menu.joystickDirectionCalls, 1);
        EXPECT_TRUE(fixture.menu.lastJoystickId ==
            M30::Types::EJoystickId::Player2);
        EXPECT_TRUE(fixture.menu.lastJoystickDirection ==
            M30::Types::EJoystickDirection::Left);
        EXPECT_EQ(application.joystickDirectionCalls, 1);

        fixture.manager.ResumeApplication();

        EXPECT_FALSE(fixture.manager.IsPaused());
        EXPECT_EQ(application.resumeCalls, 1);

        fixture.manager.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, false);

        EXPECT_EQ(application.joystickButtonCalls, 2);
        EXPECT_EQ(fixture.menu.joystickButtonCalls, 0);
    }

    TEST(ApplicationsManagerTest, InputEventRoutesLikeJoystickInputAndSystemAlwaysToMenu)
    {
        ApplicationsTestFixture fixture;
        SpyApplication application{
            fixture.sendFixture.send,
            fixture.sendFixture.randomService,
            fixture.sendFixture.strings };
        fixture.manager.SetActiveApplication(application);

        fixture.manager.OnInputEvent(
            M30::Types::EInputId::Player1JoystickButton,
            M20::Inputs::EInputEvent::SinglePress);
        EXPECT_EQ(fixture.menu.inputEventCalls, 0);
        EXPECT_EQ(application.inputEventCalls, 1);
        EXPECT_TRUE(application.lastInputId ==
            M30::Types::EInputId::Player1JoystickButton);
        EXPECT_TRUE(application.lastInputEvent ==
            M20::Inputs::EInputEvent::SinglePress);

        fixture.manager.OnInputEvent(
            M30::Types::EInputId::SystemButton,
            M20::Inputs::EInputEvent::LongPressStart);
        EXPECT_EQ(fixture.menu.inputEventCalls, 1);
        EXPECT_EQ(application.inputEventCalls, 1);
        EXPECT_TRUE(fixture.menu.lastInputId ==
            M30::Types::EInputId::SystemButton);
        EXPECT_TRUE(fixture.menu.lastInputEvent ==
            M20::Inputs::EInputEvent::LongPressStart);

        fixture.manager.PauseApplication();
        fixture.manager.OnInputEvent(
            M30::Types::EInputId::Player2JoystickButton,
            M20::Inputs::EInputEvent::Repeat);
        EXPECT_EQ(fixture.menu.inputEventCalls, 2);
        EXPECT_EQ(application.inputEventCalls, 1);
        EXPECT_TRUE(fixture.menu.lastInputEvent ==
            M20::Inputs::EInputEvent::Repeat);

        fixture.manager.ResumeApplication();
        fixture.manager.OnInputEvent(
            M30::Types::EInputId::Player2JoystickButton,
            M20::Inputs::EInputEvent::DoublePress);
        EXPECT_EQ(application.inputEventCalls, 2);
        EXPECT_TRUE(application.lastInputEvent ==
            M20::Inputs::EInputEvent::DoublePress);
    }

    TEST(ApplicationsManagerTest, PhysicalSinglePressRoutesLegacyCallbacksAfterDebounce)
    {
        ApplicationsTestFixture fixture;

        fixture.manager.HandlePhysicalInput(
            M30::Types::EInputId::Player1JoystickUp,
            true,
            std::chrono::microseconds{ 0 });
        fixture.time.Advance(std::chrono::milliseconds(2));
        fixture.manager.UpdateInputs(fixture.time.GetCurrentTimeInUs());
        EXPECT_EQ(fixture.menu.joystickDirectionCalls, 0);

        fixture.time.Advance(std::chrono::milliseconds(1));
        fixture.manager.UpdateInputs(fixture.time.GetCurrentTimeInUs());
        EXPECT_EQ(fixture.menu.joystickDirectionCalls, 1);
        EXPECT_TRUE(fixture.menu.lastJoystickId ==
            M30::Types::EJoystickId::Player1);
        EXPECT_TRUE(fixture.menu.lastJoystickDirection ==
            M30::Types::EJoystickDirection::Up);
        EXPECT_EQ(fixture.menu.inputEventCalls, 1);
        EXPECT_TRUE(fixture.menu.lastInputEvent ==
            M20::Inputs::EInputEvent::Pressed);

        fixture.manager.HandlePhysicalInput(
            M30::Types::EInputId::Player1JoystickUp,
            false,
            fixture.time.GetCurrentTimeInUs());
        fixture.time.Advance(std::chrono::milliseconds(3));
        fixture.manager.UpdateInputs(fixture.time.GetCurrentTimeInUs());
        EXPECT_EQ(fixture.menu.joystickDirectionCalls, 2);
        EXPECT_TRUE(fixture.menu.lastJoystickDirection ==
            M30::Types::EJoystickDirection::Centered);

        fixture.manager.HandlePhysicalInput(
            M30::Types::EInputId::Player1JoystickButton,
            true,
            fixture.time.GetCurrentTimeInUs());
        fixture.time.Advance(std::chrono::milliseconds(5));
        fixture.manager.UpdateInputs(fixture.time.GetCurrentTimeInUs());
        EXPECT_EQ(fixture.menu.joystickButtonCalls, 1);
        EXPECT_TRUE(fixture.menu.lastJoystickButtonState);

        fixture.manager.HandlePhysicalInput(
            M30::Types::EInputId::SystemButton,
            true,
            fixture.time.GetCurrentTimeInUs());
        fixture.time.Advance(std::chrono::milliseconds(19));
        fixture.manager.UpdateInputs(fixture.time.GetCurrentTimeInUs());
        EXPECT_EQ(fixture.menu.systemButtonCalls, 0);
        fixture.time.Advance(std::chrono::milliseconds(1));
        fixture.manager.UpdateInputs(fixture.time.GetCurrentTimeInUs());
        EXPECT_EQ(fixture.menu.systemButtonCalls, 1);
        EXPECT_TRUE(fixture.menu.lastSystemButtonState);
    }

    TEST(ApplicationsManagerTest, PauseResumeAndStopRestoreAndReapplyInputProfiles)
    {
        ApplicationsTestFixture fixture;
        SpyApplication application{
            fixture.sendFixture.send,
            fixture.sendFixture.randomService,
            fixture.sendFixture.strings };
        application.applyCustomInputs = true;
        const auto inputId = M30::Types::EInputId::Player2JoystickUp;
        const auto menuSettings = fixture.manager.GetInputSettings(inputId);
        EXPECT_TRUE(menuSettings.kind ==
            M20::Inputs::EInputKind::SinglePress);

        fixture.manager.SetActiveApplication(application);
        application.Start();
        EXPECT_TRUE(application.setCustomInputResult);
        EXPECT_TRUE(fixture.manager.GetInputSettings(inputId).kind ==
            M20::Inputs::EInputKind::RepeatLongPress);

        fixture.manager.PauseApplication();
        EXPECT_TRUE(fixture.manager.GetInputSettings(inputId).kind ==
            M20::Inputs::EInputKind::SinglePress);

        fixture.manager.ResumeApplication();
        EXPECT_TRUE(application.setCustomInputResult);
        EXPECT_TRUE(fixture.manager.GetInputSettings(inputId).kind ==
            M20::Inputs::EInputKind::RepeatLongPress);

        fixture.manager.StopApplication(
            M20::Applications::EApplicationId::Pong);
        EXPECT_EQ(fixture.manager.GetActiveApplication(), nullptr);
        EXPECT_TRUE(fixture.manager.GetInputSettings(inputId).kind ==
            M20::Inputs::EInputKind::SinglePress);
    }

    TEST(ApplicationsManagerTest, RunTicksMenuOrActiveApplication)
    {
        ApplicationsTestFixture fixture;

        fixture.manager.PauseApplication();
        EXPECT_FALSE(fixture.manager.IsPaused());

        fixture.manager.Run();
        EXPECT_EQ(fixture.menu.tickCalls, 1);

        SpyApplication application{
            fixture.sendFixture.send,
            fixture.sendFixture.randomService,
            fixture.sendFixture.strings };
        fixture.manager.SetActiveApplication(application);
        fixture.manager.PauseApplication();

        fixture.manager.Run();
        EXPECT_EQ(fixture.menu.tickCalls, 1);
        EXPECT_EQ(application.tickCalls, 1);

        fixture.manager.ResumeApplication();
        fixture.manager.Run();
        EXPECT_EQ(fixture.menu.tickCalls, 1);
        EXPECT_EQ(application.tickCalls, 2);
    }

    TEST(ApplicationsManagerTest, ResumeWithoutActiveApplicationKeepsState)
    {
        ApplicationsTestFixture fixture;

        fixture.manager.ResumeApplication();

        EXPECT_FALSE(fixture.manager.IsPaused());
        EXPECT_EQ(fixture.manager.GetActiveApplication(), nullptr);
        EXPECT_EQ(fixture.menu.resumeCalls, 0);
        EXPECT_EQ(fixture.menu.tickCalls, 0);
    }

    TEST(ApplicationsManagerTest, StartAndStopApplicationManageLifecycleAndDeviceResets)
    {
        ApplicationsTestFixture fixture;

        fixture.manager.StartApplication(M20::Applications::EApplicationId::Menu);
        EXPECT_EQ(fixture.manager.GetActiveApplication(), nullptr);
        EXPECT_FALSE(fixture.manager.IsPaused());
        EXPECT_EQ(fixture.menu.startCalls, 0);

        fixture.manager.StartApplication(M20::Applications::EApplicationId::Pong);

        auto* pong = fixture.manager.GetActiveApplication();
        ASSERT_NE(pong, nullptr);
        EXPECT_TRUE(pong->GetState() ==
            M20::Applications::IApplication::EState::Running);
        EXPECT_FALSE(fixture.manager.IsPaused());
        EXPECT_FALSE(fixture.manager.IsMenuApplicationActive());
        ASSERT_EQ(fixture.sendFixture.i2cOutputMessages.sent.size(), 4U);
        EXPECT_TRUE(fixture.sendFixture.i2cOutputMessages.sent[0].type ==
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004Line);
        EXPECT_EQ(
            std::string(
                fixture.sendFixture.i2cOutputMessages.sent[0]
                    .lcd2004Line.content.data())
                .substr(0, 4),
            "Pong");

        fixture.manager.StartApplication(
            M20::Applications::EApplicationId::AutoRun);

        auto* autoRun = fixture.manager.GetActiveApplication();
        ASSERT_NE(autoRun, nullptr);
        EXPECT_TRUE(autoRun->GetState() ==
            M20::Applications::IApplication::EState::Running);
        EXPECT_EQ(fixture.sendFixture.i2cOutputMessages.sent.size(), 8U);

        fixture.manager.StopApplication(
            M20::Applications::EApplicationId::AutoRun);

        EXPECT_EQ(fixture.manager.GetActiveApplication(), nullptr);
        EXPECT_FALSE(fixture.manager.IsPaused());
        EXPECT_EQ(fixture.menu.startCalls, 0);
        EXPECT_EQ(fixture.sendFixture.i2cOutputMessages.sent.size(), 18U);
        EXPECT_EQ(fixture.sendFixture.sevenSegmentsMessages.sent.size(), 15U);
        EXPECT_EQ(fixture.sendFixture.ledStripsMessages.sent.size(), 2259U);
    }

    TEST(ApplicationsManagerTest, SetActiveApplicationToMenuMakesMenuActive)
    {
        ApplicationsTestFixture fixture;

        fixture.manager.SetActiveApplication(fixture.menu);

        EXPECT_TRUE(fixture.manager.IsMenuApplicationActive());
        EXPECT_EQ(fixture.manager.GetActiveApplication(), &fixture.menu);

        fixture.manager.Run();
        EXPECT_EQ(fixture.menu.tickCalls, 1);
    }

    TEST(ApplicationsManagerTest, GetNvsSettingsReturnsConfiguredSettings)
    {
        ApplicationsTestFixture fixture;

        EXPECT_EQ(&fixture.manager.GetNvsSettings(), &fixture.nvsSettings);
    }

    TEST(ApplicationsManagerTest, SyncMethodsDelegateToNvsObjects)
    {
        ApplicationsTestFixture fixture;
        using M20::Nvs::NvsApplicationsInfo;
        using M20::Nvs::NvsSettings;
        auto& nvs = fixture.nvsService;
        nvs.uint32Values[NvsSettings::LOG_LEVELS_KEY] =
            fixture.sendFixture.log.GetLogLevels();
        nvs.uint8Values[NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY] =
            fixture.nvsSettings.Get7SegmentsBrightness();
        nvs.uint8Values[NvsSettings::LED_STRIPS_BRIGHTNESS_KEY] =
            fixture.nvsSettings.GetLedStripsBrightness();
        nvs.uint8Values[NvsSettings::BUZZER_VOLUME_KEY] =
            fixture.nvsSettings.GetBuzzerVolume();
        nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY] =
            fixture.nvsSettings.GetLastSelectedApplicationIndex();
        nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY] =
            fixture.nvsSettings.GetLastSelectedViewModeIndex();
        nvs.uint8Values[
            NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY] =
            fixture.nvsSettings.GetLastSelectedApplicationTypeIndex();
        nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY] =
            fixture.nvsSettings.GetLastSelectedTagIndex();

        fixture.manager.SyncNvsSettings();

        EXPECT_EQ(nvs.commitAndCloseCalls, 1);
        EXPECT_EQ(nvs.currentNamespace, NvsSettings::NAMESPACE);
        EXPECT_EQ(nvs.writeUint8Calls, 0);
        EXPECT_EQ(nvs.writeUint16Calls, 0);
        EXPECT_EQ(nvs.writeUint32Calls, 0);

        fixture.manager.SyncNvsApplicationsInfo();

        EXPECT_EQ(nvs.commitAndCloseCalls, 2);
        EXPECT_EQ(nvs.currentNamespace, NvsApplicationsInfo::NAMESPACE);
        EXPECT_EQ(nvs.writeBlobCalls, 0);
    }

    TEST(ApplicationsManagerTest, GeneralSettingsSettersStoreAndApply)
    {
        ApplicationsTestFixture fixture;

        fixture.manager.Set7SegmentsBrightness(3);
        EXPECT_EQ(fixture.manager.Get7SegmentsBrightness(), 3);
        EXPECT_EQ(fixture.nvsSettings.Get7SegmentsBrightness(), 3);
        ASSERT_EQ(fixture.sendFixture.sevenSegmentsMessages.sent.size(), 1U);
        const auto& brightness =
            fixture.sendFixture.sevenSegmentsMessages.sent[0];
        EXPECT_TRUE(brightness.type ==
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message::
                EType::Tm1637Brightness);
        EXPECT_EQ(brightness.tm1637Brightness.brightness, 3);

        fixture.manager.SetLedStripsBrightness(45);
        EXPECT_EQ(fixture.manager.GetLedStripsBrightness(), 45);
        EXPECT_EQ(fixture.nvsSettings.GetLedStripsBrightness(), 45);
        ASSERT_EQ(fixture.sendFixture.ledStripsMessages.sent.size(), 1U);
        EXPECT_EQ(
            fixture.sendFixture.ledStripsMessages.sent[0].brightness.percentage,
            45);

        fixture.manager.SetBuzzerVolume(25);
        EXPECT_EQ(fixture.manager.GetBuzzerVolume(), 25);
        EXPECT_EQ(fixture.nvsSettings.GetBuzzerVolume(), 25);
        ASSERT_EQ(
            fixture.sendFixture.passiveBuzzerMessages.sent.size(), 1U);
        EXPECT_TRUE(fixture.sendFixture.passiveBuzzerMessages.sent[0].type ==
            M30::PassiveBuzzer::PassiveBuzzerQueue::Message::EType::SetDutyCycle);
        EXPECT_EQ(
            fixture.sendFixture.passiveBuzzerMessages.sent[0]
                .setDutyCycle.dutyCyclePercentage,
            25);
    }

    TEST(ApplicationsManagerTest, BuzzerVolumeIsClampedToFifty)
    {
        ApplicationsTestFixture fixture;

        fixture.manager.SetBuzzerVolume(80);

        EXPECT_EQ(fixture.manager.GetBuzzerVolume(), 50);
        ASSERT_EQ(
            fixture.sendFixture.passiveBuzzerMessages.sent.size(), 1U);
        EXPECT_EQ(
            fixture.sendFixture.passiveBuzzerMessages.sent[0]
                .setDutyCycle.dutyCyclePercentage,
            50);
    }

    TEST(ApplicationsManagerTest, BuzzerPreviewSendsToneAndStop)
    {
        ApplicationsTestFixture fixture;

        fixture.manager.PlayBuzzerPreview(30);

        ASSERT_EQ(
            fixture.sendFixture.passiveBuzzerMessages.sent.size(), 3U);
        using Message =
            M30::PassiveBuzzer::PassiveBuzzerQueue::Message;
        const auto& sent = fixture.sendFixture.passiveBuzzerMessages.sent;
        EXPECT_TRUE(sent[0].type == Message::EType::SetFrequency);
        EXPECT_EQ(sent[0].setFrequency.frequency, 1000U);
        EXPECT_TRUE(sent[1].type == Message::EType::SetDutyCycle);
        EXPECT_EQ(sent[1].setDutyCycle.dutyCyclePercentage, 30);
        EXPECT_TRUE(sent[2].type == Message::EType::Play);

        fixture.manager.StopBuzzerPreview();

        ASSERT_EQ(
            fixture.sendFixture.passiveBuzzerMessages.sent.size(), 4U);
        EXPECT_TRUE(fixture.sendFixture.passiveBuzzerMessages.sent[3].type ==
            Message::EType::Stop);
    }
}
