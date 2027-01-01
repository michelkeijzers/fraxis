// @file ApplicationsTaskTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "ApplicationsTestSupport.hpp"
#include "../../../main/M00_System/DiagnosticsManager.hpp"
#include "../../../main/M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "../../../main/M00_System/WatchDog.hpp"
#include "../../../main/M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../../main/M20_Applications/Applications/IApplication.hpp"
#include "../../../main/M20_Applications/ApplicationsTask.hpp"
#include "../../../main/M20_Applications/Nvs/NvsSettings.hpp"
#include "../../../main/M27_Menu/States/ApplicationSelectionStates.hpp"
#include "../../../main/M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../../main/M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../../main/M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../../main/M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../../main/M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../../main/M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../../main/M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../../main/M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../../main/M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "../M00_System/M00TestDoubles.hpp"
#include <chrono>
#include <memory>
#include <string>

namespace M20::ApplicationsTaskTests
{
    using namespace M20::UnitTests;

    struct StopRunLoop
    {
    };

    class StopOnDelayRtosTask final : public M81::RtosTask::IRtosTask
    {
    public:
        void Start() override { ++startCalls; }

        bool DelayTask(uint32_t microSeconds) override
        {
            ++delayCalls;
            lastDelayUs = microSeconds;
            throw StopRunLoop{};
        }

        uint32_t GetTaskTickCount() override { return 0; }
        uint32_t GetStackFreeBytes() override { return 0; }

        int startCalls = 0;
        int delayCalls = 0;
        uint32_t lastDelayUs = 0;
    };

    class AdvanceTimeOnDelayRtosTask final : public M81::RtosTask::IRtosTask
    {
    public:
        explicit AdvanceTimeOnDelayRtosTask(
            M27::MenuTests::TestTimeUtilities& time)
        :
            _time(time)
        {
        }

        void Start() override { ++startCalls; }

        bool DelayTask(uint32_t) override
        {
            ++delayCalls;
            _time.Advance(std::chrono::milliseconds(5));
            if (delayCalls >= 2)
            {
                throw StopRunLoop{};
            }
            return true;
        }

        uint32_t GetTaskTickCount() override { return 0; }
        uint32_t GetStackFreeBytes() override { return 0; }

        int startCalls = 0;
        int delayCalls = 0;

    private:
        M27::MenuTests::TestTimeUtilities& _time;
    };

    struct ApplicationsTaskFixture
    {
        ApplicationsTaskFixture()
        :
            diagnosticsManager(
                applications.sendFixture.assertion,
                applications.sendFixture.strings,
                diagnosticsUart),
            diagnosticsWriter(
                diagnosticsQueue,
                applications.sendFixture.assertion,
                applications.sendFixture.log,
                applications.sendFixture.strings),
            watchDog(
                diagnosticsManager,
                diagnosticsWriter,
                applications.time,
                applications.sendFixture.assertion),
            task(
                applications.manager,
                i2cInputQueue,
                i2cOutputQueue,
                ledStripsQueue,
                passiveBuzzerQueue,
                sevenSegmentsDisplaysQueue,
                spiInputQueue,
                spiOutputQueue,
                applications.nvsService,
                watchDog,
                applications.sendFixture.assertion,
                applications.sendFixture.log,
                applications.sendFixture.strings,
                applications.time)
        {
        }

        ApplicationsTestFixture applications;

        RecordingRtosQueue<M30::I2c::I2cInputQueue::Message> i2cInputMessages;
        M30::I2c::I2cInputQueue i2cInputQueue{ i2cInputMessages };
        RecordingRtosQueue<M30::I2c::I2cOutputQueue::Message> i2cOutputMessages;
        M30::I2c::I2cOutputQueue i2cOutputQueue{ i2cOutputMessages };
        RecordingRtosQueue<M30::LedStrips::LedStripsQueue::Message>
            ledStripsMessages;
        M30::LedStrips::LedStripsQueue ledStripsQueue{ ledStripsMessages };
        RecordingRtosQueue<M30::PassiveBuzzer::PassiveBuzzerQueue::Message>
            passiveBuzzerMessages;
        M30::PassiveBuzzer::PassiveBuzzerQueue passiveBuzzerQueue{
            passiveBuzzerMessages };
        RecordingRtosQueue<
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message>
            sevenSegmentsMessages;
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue
            sevenSegmentsDisplaysQueue{ sevenSegmentsMessages };
        RecordingRtosQueue<M30::Spi::SpiInputQueue::Message> spiInputMessages;
        M30::Spi::SpiInputQueue spiInputQueue{ spiInputMessages };
        RecordingRtosQueue<M30::Spi::SpiOutputQueue::Message> spiOutputMessages;
        M30::Spi::SpiOutputQueue spiOutputQueue{ spiOutputMessages };
        RecordingRtosQueue<M30::Diagnostics::DiagnosticsQueue::Message>
            diagnosticsMessages;
        M30::Diagnostics::DiagnosticsQueue diagnosticsQueue{
            diagnosticsMessages };
        M00::UnitTests::RecordingUartService diagnosticsUart;
        M00::DiagnosticsManager diagnosticsManager;
        M00::Queues::DiagnosticsQueueWriter diagnosticsWriter;
        M00::WatchDog watchDog;
        M20::ApplicationsTask task;
    };

    TEST(ApplicationsTaskTest, ConstructorWiresManagerQueuesAndNvsApplicationsInfo)
    {
        ApplicationsTaskFixture fixture;

        EXPECT_EQ(
            &fixture.applications.manager.GetMenuApplication(),
            &fixture.applications.menu);
        EXPECT_NE(
            &fixture.applications.manager.GetQueueWriters(),
            &fixture.applications.sendFixture.queueWriters);
        EXPECT_NE(
            &fixture.applications.manager.GetNvsApplicationsInfo(),
            &fixture.applications.applicationsInfo);
    }

    TEST(ApplicationsTaskTest, InitializeDelegatesToApplicationsManager)
    {
        ApplicationsTaskFixture fixture;

        fixture.task.Initialize();

        EXPECT_EQ(fixture.applications.menu.startCalls, 1);
    }

    TEST(ApplicationsTaskTest, RunRestoresNvsHandlesPhysicalInputAndSendsHeartBeat)
    {
        using M20::Nvs::NvsApplicationsInfo;
        using M20::Nvs::NvsSettings;

        ApplicationsTaskFixture fixture;
        auto& nvs = fixture.applications.nvsService;
        nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY] = 2;
        nvs.uint8Values[
            NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY] = 3;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY] = 1;

        M30::I2c::I2cInputQueue::Message inputMessage{};
        inputMessage.type =
            M30::I2c::I2cInputQueue::Message::EType::PhysicalInput;
        inputMessage.physicalInput.id =
            M30::Types::EInputId::Player1JoystickUp;
        inputMessage.physicalInput.pressed = true;
        fixture.i2cInputMessages.PushReceived(inputMessage);

        auto rtosTask = std::make_unique<StopOnDelayRtosTask>();
        auto* rtosTaskPtr = rtosTask.get();
        fixture.task.SetRtosTask(std::move(rtosTask));

        EXPECT_THROW(fixture.task.Run(), StopRunLoop);

        auto& selection = fixture.applications.menu.GetStates()
            .GetApplicationSelectionStates();
        EXPECT_EQ(selection.GetSelectedApplicationIndex(), 0);
        EXPECT_EQ(selection.GetSelectedViewMode(), M27::States::
            ApplicationSelectionStates::EViewMode::MostUsed);
        EXPECT_TRUE(selection.GetSelectedApplicationType() ==
            M20::Applications::Application::EType::Utility);
        EXPECT_EQ(selection.GetSelectedTagIndex(), 1);
        EXPECT_EQ(selection.GetSelectableTags().size(), 2U);
        EXPECT_EQ(selection.GetSelectableApplicationIndices().size(), 1U);

        EXPECT_EQ(nvs.namespaces.size(), 2U);
        EXPECT_EQ(nvs.namespaces[0], NvsSettings::NAMESPACE);
        EXPECT_EQ(nvs.namespaces[1], NvsApplicationsInfo::NAMESPACE);
        EXPECT_EQ(nvs.closeCalls, 0);
        EXPECT_EQ(nvs.commitAndCloseCalls, 2);
        EXPECT_EQ(nvs.writeBlobCalls, 3);

        EXPECT_EQ(fixture.i2cInputMessages.receiveCalls, 2);
        EXPECT_EQ(fixture.spiInputMessages.receiveCalls, 1);
        EXPECT_EQ(fixture.applications.menu.tickCalls, 1);

        ASSERT_EQ(fixture.diagnosticsMessages.sent.size(), 2U);
        const auto& applicationData = fixture.diagnosticsMessages.sent[0];
        EXPECT_TRUE(applicationData.type ==
            M30::Diagnostics::DiagnosticsQueue::Message::EType::ApplicationData);
        EXPECT_TRUE(applicationData.applicationData.header.taskId ==
            M30::Types::ETaskId::ApplicationsTask);
        EXPECT_EQ(applicationData.applicationData.header.timeStamp.count(), 0);
        EXPECT_EQ(std::string(applicationData.applicationData.appName.data()),
            "Menu");
        EXPECT_TRUE(applicationData.applicationData.state ==
            M30::Types::EApplicationState::Idle);
        EXPECT_EQ(applicationData.applicationData.timeInStateMs, 0U);

        const auto& heartbeat = fixture.diagnosticsMessages.sent[1];
        EXPECT_TRUE(heartbeat.type ==
            M30::Diagnostics::DiagnosticsQueue::Message::EType::HeartBeat);
        EXPECT_TRUE(heartbeat.heartBeat.header.taskId ==
            M30::Types::ETaskId::ApplicationsTask);
        EXPECT_EQ(heartbeat.heartBeat.header.timeStamp.count(), 0);

        EXPECT_EQ(rtosTaskPtr->delayCalls, 1);
        EXPECT_EQ(rtosTaskPtr->lastDelayUs, 1U);
    }

    TEST(ApplicationsTaskTest, RunLoadsSystemSettingsIntoManagerAndAppliesThem)
    {
        using NvsSettings = M20::Nvs::NvsSettings;

        ApplicationsTaskFixture fixture;
        auto& nvs = fixture.applications.nvsService;
        nvs.uint8Values[NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY] = 6;
        nvs.uint8Values[NvsSettings::LED_STRIPS_BRIGHTNESS_KEY] = 65;
        nvs.uint8Values[NvsSettings::BUZZER_VOLUME_KEY] = 15;
        nvs.uint8Values[NvsSettings::LCD_BACKLIGHT_KEY] = 0;

        auto rtosTask = std::make_unique<StopOnDelayRtosTask>();
        fixture.task.SetRtosTask(std::move(rtosTask));

        EXPECT_THROW(fixture.task.Run(), StopRunLoop);

        EXPECT_EQ(fixture.applications.manager.Get7SegmentsBrightness(), 6);
        EXPECT_EQ(fixture.applications.manager.GetLedStripsBrightness(), 65);
        EXPECT_EQ(fixture.applications.manager.GetBuzzerVolume(), 15);
        EXPECT_TRUE(fixture.applications.manager.GetSoundEnabled());
        EXPECT_FALSE(fixture.applications.manager.GetLcdBacklightEnabled());

        bool foundBacklight = false;
        for (const auto& message : fixture.i2cOutputMessages.sent)
        {
            if (message.type ==
                M30::I2c::I2cOutputQueue::Message::EType::Lcd2004BacklightEnabled)
            {
                foundBacklight = true;
                EXPECT_FALSE(message.lcd2004BacklightEnabled.enabled);
            }
        }
        EXPECT_TRUE(foundBacklight);

        const auto& sevenMessages = fixture.sevenSegmentsMessages.sent;
        ASSERT_EQ(sevenMessages.size(), 3U);
        for (const auto& message : sevenMessages)
        {
            EXPECT_TRUE(message.type == M30::SevenSegmentsDisplays::
                SevenSegmentsDisplaysQueue::Message::EType::Tm1637Brightness);
            EXPECT_EQ(message.tm1637Brightness.brightness, 6);
        }
        ASSERT_EQ(fixture.ledStripsMessages.sent.size(), 1U);
        EXPECT_EQ(fixture.ledStripsMessages.sent[0]
            .brightness.percentage, 65);
        ASSERT_EQ(fixture.passiveBuzzerMessages.sent.size(), 1U);
        EXPECT_EQ(fixture.passiveBuzzerMessages.sent[0]
            .setDutyCycle.dutyCyclePercentage, 15);
    }

    TEST(ApplicationsTaskTest, RunUpdatesInputTimersEachLoop)
    {
        ApplicationsTaskFixture fixture;
        M30::I2c::I2cInputQueue::Message inputMessage{};
        inputMessage.type =
            M30::I2c::I2cInputQueue::Message::EType::PhysicalInput;
        inputMessage.physicalInput.id =
            M30::Types::EInputId::Player1JoystickButton;
        inputMessage.physicalInput.pressed = true;
        fixture.i2cInputMessages.PushReceived(inputMessage);

        auto rtosTask = std::make_unique<AdvanceTimeOnDelayRtosTask>(
            fixture.applications.time);
        fixture.task.SetRtosTask(std::move(rtosTask));

        EXPECT_THROW(fixture.task.Run(), StopRunLoop);

        EXPECT_EQ(fixture.applications.menu.inputEventCalls, 1);
        EXPECT_TRUE(fixture.applications.menu.lastInputEvent ==
            M20::Inputs::EInputEvent::Pressed);
        EXPECT_TRUE(fixture.applications.menu.lastInputId ==
            M30::Types::EInputId::Player1JoystickButton);
    }

    TEST(ApplicationsTaskTest, RunReplacesInvalidNvsMenuValuesWithDefaults)
    {
        using M20::Applications::ApplicationsInfo;
        using M20::Applications::IApplication;
        using M27::States::ApplicationSelectionStates;
        using NvsSettings = M20::Nvs::NvsSettings;

        ApplicationsTaskFixture fixture;
        auto& nvs = fixture.applications.nvsService;
        nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY] =
            ApplicationsInfo::NUMBER_OF_APPLICATIONS;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY] =
            ApplicationSelectionStates::NUMBER_OF_VIEW_MODES;
        nvs.uint8Values[
            NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY] =
            IApplication::NUMBER_OF_TYPES;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY] =
            IApplication::NUMBER_OF_TAGS;

        auto rtosTask = std::make_unique<StopOnDelayRtosTask>();
        fixture.task.SetRtosTask(std::move(rtosTask));

        EXPECT_THROW(fixture.task.Run(), StopRunLoop);

        auto& selection = fixture.applications.menu.GetStates()
            .GetApplicationSelectionStates();
        EXPECT_EQ(selection.GetSelectedApplicationIndex(), 0);
        EXPECT_EQ(selection.GetSelectedViewMode(),
            ApplicationSelectionStates::EViewMode::All);
        EXPECT_TRUE(selection.GetSelectedApplicationType() ==
            M20::Applications::Application::EType::Game);
        EXPECT_EQ(selection.GetSelectedTagIndex(), 0);
    }

    TEST(ApplicationsTaskTest, RunRejectsApplicationIndexOutsideSelectableApplications)
    {
        using M20::Applications::Application;
        using M27::States::ApplicationSelectionStates;
        using NvsSettings = M20::Nvs::NvsSettings;

        ApplicationsTaskFixture fixture;
        auto& nvs = fixture.applications.nvsService;
        nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY] = 1;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY] =
            static_cast<uint8_t>(
                ApplicationSelectionStates::EViewMode::All);
        nvs.uint8Values[
            NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY] =
            static_cast<uint8_t>(Application::EType::Game);
        nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY] = 0;

        auto rtosTask = std::make_unique<StopOnDelayRtosTask>();
        fixture.task.SetRtosTask(std::move(rtosTask));

        EXPECT_THROW(fixture.task.Run(), StopRunLoop);

        auto& selection = fixture.applications.menu.GetStates()
            .GetApplicationSelectionStates();
        const auto selectableApplications =
            selection.GetSelectableApplicationIndices();
        ASSERT_EQ(selectableApplications.size(), 1U);
        EXPECT_EQ(selectableApplications[0], 1);
        EXPECT_EQ(selection.GetSelectedApplicationIndex(), 0);
    }

    TEST(ApplicationsTaskTest, RunRejectsTagIndexOutsideSelectableTagsForRestoredType)
    {
        using M20::Applications::Application;
        using M27::States::ApplicationSelectionStates;
        using NvsSettings = M20::Nvs::NvsSettings;

        ApplicationsTaskFixture fixture;
        auto& nvs = fixture.applications.nvsService;
        nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY] =
            static_cast<uint8_t>(ApplicationSelectionStates::EViewMode::Tag);
        nvs.uint8Values[
            NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY] =
            static_cast<uint8_t>(Application::EType::Game);
        nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY] = 8;

        auto rtosTask = std::make_unique<StopOnDelayRtosTask>();
        fixture.task.SetRtosTask(std::move(rtosTask));

        EXPECT_THROW(fixture.task.Run(), StopRunLoop);

        auto& selection = fixture.applications.menu.GetStates()
            .GetApplicationSelectionStates();
        ASSERT_EQ(selection.GetSelectableTags().size(), 8U);
        EXPECT_EQ(selection.GetSelectedTagIndex(), 0);
        EXPECT_TRUE(selection.GetSelectedViewMode() ==
            ApplicationSelectionStates::EViewMode::Tag);
        const auto selectableApplications =
            selection.GetSelectableApplicationIndices();
        ASSERT_EQ(selectableApplications.size(), 1U);
        EXPECT_EQ(selectableApplications[0], 1);
    }

    TEST(ApplicationsTaskTest, RunRejectsTagIndexWhenRestoredTypeHasNoTags)
    {
        using M20::Applications::Application;
        using M27::States::ApplicationSelectionStates;
        using NvsSettings = M20::Nvs::NvsSettings;

        ApplicationsTaskFixture fixture;
        auto& nvs = fixture.applications.nvsService;
        nvs.uint16Values[NvsSettings::LAST_SELECTED_APPLICATION_INDEX_KEY] = 0;
        nvs.uint8Values[NvsSettings::LAST_SELECTED_VIEW_MODE_INDEX_KEY] =
            static_cast<uint8_t>(
                ApplicationSelectionStates::EViewMode::All);
        nvs.uint8Values[
            NvsSettings::LAST_SELECTED_APPLICATION_TYPE_INDEX_KEY] =
            static_cast<uint8_t>(Application::EType::Tool);
        nvs.uint8Values[NvsSettings::LAST_SELECTED_TAG_INDEX_KEY] = 1;

        auto rtosTask = std::make_unique<StopOnDelayRtosTask>();
        fixture.task.SetRtosTask(std::move(rtosTask));

        EXPECT_THROW(fixture.task.Run(), StopRunLoop);

        auto& selection = fixture.applications.menu.GetStates()
            .GetApplicationSelectionStates();
        EXPECT_TRUE(selection.GetSelectableTags().empty());
        EXPECT_EQ(selection.GetSelectedTagIndex(), 0);
    }

    TEST(ApplicationsTaskTest, TaskEntryRunsTask)
    {
        ApplicationsTaskFixture fixture;
        auto rtosTask = std::make_unique<StopOnDelayRtosTask>();
        auto* rtosTaskPtr = rtosTask.get();
        fixture.task.SetRtosTask(std::move(rtosTask));

        EXPECT_THROW(
            M20::ApplicationsTask::TaskEntry(&fixture.task), StopRunLoop);

        EXPECT_EQ(rtosTaskPtr->delayCalls, 1);
        EXPECT_EQ(fixture.applications.menu.tickCalls, 1);
    }
}
