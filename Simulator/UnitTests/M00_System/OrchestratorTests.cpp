// @file OrchestratorTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <algorithm>
#include <chrono>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include "../../../main/M00_System/DiagnosticsManager.hpp"
#include "../../../main/M00_System/Orchestrator.hpp"
#include "../../../main/M00_System/WatchDog.hpp"
#include "../../../main/M10_Composition/Context.hpp"
#include "../../../main/M10_Composition/ServicesContext.hpp"
#include "../../../main/M10_Composition/UtilitiesContext.hpp"
#include "../../../main/M10_Composition/WindowsBuilder.hpp"
#include "../../../main/M80_Services/NvsService/INvsService.hpp"
#include "../../../main/M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../../main/M81_RtosServices/RtosService/IRtosService.hpp"
#include "../../../main/M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "../../../main/M90_Utilities/Algorithm/Algorithm.hpp"
#include "../../../main/M90_Utilities/Container/ContainerUtilities.hpp"
#include "../../../main/M90_Utilities/Math/MathUtilities.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M90_Utilities/TestDoubles.hpp"
#include "M00TestDoubles.hpp"

namespace M00::OrchestratorTests
{
    namespace
    {
        std::vector<M30::Types::ETaskId> recoveredTasks;
        std::vector<M30::Types::ETaskId> restartedTasks;

        void RecordRecovery(M30::Types::ETaskId taskId)
        {
            recoveredTasks.push_back(taskId);
        }

        void RecordRestart(M30::Types::ETaskId taskId)
        {
            restartedTasks.push_back(taskId);
        }

        class TestRtosTask final : public M81::RtosTask::IRtosTask
        {
        public:
            TestRtosTask(
                std::string name,
                std::vector<std::string>& startedTaskNames)
            : _name(std::move(name)),
              _startedTaskNames(startedTaskNames)
            {
            }

            void Start() override
            {
                ++startCalls;
                _startedTaskNames.push_back(_name);
            }

            bool DelayTask(uint32_t) override
            {
                return true;
            }

            uint32_t GetTaskTickCount() override
            {
                return 0;
            }

            uint32_t GetStackFreeBytes() override
            {
                return 0;
            }

            const std::string& GetName() const
            {
                return _name;
            }

            int startCalls = 0;

        private:
            std::string _name;
            std::vector<std::string>& _startedTaskNames;
        };

        class TestRtosQueue final : public M81::RtosQueue::RtosQueue
        {
        public:
            explicit TestRtosQueue(M90::Assert::IAssert& assertion)
            : RtosQueue(assertion)
            {
            }

            bool Send(const void*, uint32_t) override
            {
                ++sendCalls;
                return true;
            }

            bool Receive(void*, uint32_t) override
            {
                ++receiveCalls;
                return false;
            }

            bool Peek(void*, uint32_t) override
            {
                return false;
            }

            [[nodiscard]] uint32_t MessagesWaiting() const override
            {
                return 0;
            }

            [[nodiscard]] uint32_t SpacesAvailable() const override
            {
                return 0;
            }

            int sendCalls = 0;
            int receiveCalls = 0;
        };

        class TestRtosService final : public M81::RtosService::IRtosService
        {
        public:
            explicit TestRtosService(M90::Assert::IAssert& assertion)
            : _assertion(assertion)
            {
            }

            std::unique_ptr<M81::RtosTask::IRtosTask> CreateTask(
                TaskFunction_t,
                const char* name,
                uint32_t,
                uint8_t,
                uint8_t,
                void*) override
            {
                std::string taskName = (name != nullptr) ? name : "";
                createdTaskNames.push_back(taskName);
                return std::make_unique<TestRtosTask>(
                    taskName, startedTaskNames);
            }

            std::unique_ptr<M81::RtosQueue::RtosQueue> CreateQueue(
                uint32_t,
                uint32_t) override
            {
                return std::make_unique<TestRtosQueue>(_assertion);
            }

            uint32_t GetFreeHeapBytes() override { return 0; }

            uint32_t GetMinimumFreeHeapBytes() override { return 0; }

            uint32_t GetLargestFreeBlockBytes() override { return 0; }

            PlatformInfo GetPlatformInfo() override
            {
                return { "Test", "Unknown", "test", 0u,
                    "Jan 1 2026", "12:00:00", "unknown", "none" };
            }

            std::vector<std::string> createdTaskNames;
            std::vector<std::string> startedTaskNames;

        private:
            M90::Assert::IAssert& _assertion;
        };

        class TestNvsService final : public M80::NvsService::INvsService
        {
        public:
            esp_err_t Initialize() override
            {
                ++initializeCalls;
                return initializeResult;
            }

            void SetPartition(std::string_view) override {}
            void SetNamespace(std::string_view) override {}

            esp_err_t ReadString(
                std::string_view,
                std::string& value) override
            {
                value.clear();
                return ESP_ERR_NVS_NOT_FOUND;
            }

            esp_err_t WriteString(std::string_view, std::string_view) override
            {
                return ESP_OK;
            }

            esp_err_t ReadUint8(std::string_view, uint8_t& value) override
            {
                value = 0;
                return ESP_ERR_NVS_NOT_FOUND;
            }

            esp_err_t WriteUint8(std::string_view, uint8_t) override
            {
                return ESP_OK;
            }

            esp_err_t ReadUint16(std::string_view, uint16_t& value) override
            {
                value = 0;
                return ESP_ERR_NVS_NOT_FOUND;
            }

            esp_err_t WriteUint16(std::string_view, uint16_t) override
            {
                return ESP_OK;
            }

            esp_err_t ReadUint32(std::string_view, uint32_t& value) override
            {
                value = 0;
                return ESP_ERR_NVS_NOT_FOUND;
            }

            esp_err_t WriteUint32(std::string_view, uint32_t) override
            {
                return ESP_OK;
            }

            esp_err_t ReadBlob(
                std::string_view,
                uint8_t*,
                size_t& length) override
            {
                length = 0;
                return ESP_ERR_NVS_NOT_FOUND;
            }

            esp_err_t WriteBlob(
                std::string_view,
                const uint8_t*,
                size_t) override
            {
                return ESP_OK;
            }

            esp_err_t EraseKey(std::string_view) override
            {
                return ESP_OK;
            }

            esp_err_t EraseNamespace() override
            {
                return ESP_OK;
            }

            esp_err_t Close() override
            {
                return ESP_OK;
            }

            bool GetStats(M80::NvsService::NvsStats &) override
            {
                return false;
            }

            esp_err_t CommitAndClose() override
            {
                return ESP_OK;
            }

            esp_err_t initializeResult = ESP_OK;
            int initializeCalls = 0;
        };

        class RecordingLog : public M90::UnitTests::TestLog
        {
        public:
            void Entry(
                M30::Types::ETaskId taskId,
                std::string_view name) override
            {
                M90::UnitTests::TestLog::Entry(taskId, name);
                entryNames.emplace_back(name);
            }

            void Exit(
                M30::Types::ETaskId taskId,
                std::string_view name) override
            {
                M90::UnitTests::TestLog::Exit(taskId, name);
                exitNames.emplace_back(name);
            }

            std::vector<std::string> entryNames;
            std::vector<std::string> exitNames;
        };

        class TestBuilder final : public M10::WindowsBuilder
        {
        public:
            UnitTests::RecordingAssert* assertion = nullptr;
            UnitTests::RecordingStringUtilities* strings = nullptr;
            UnitTests::TestTimeUtilities* timeUtilities = nullptr;
            RecordingLog* log = nullptr;
            TestRtosService* rtosService = nullptr;
            TestNvsService* nvsService = nullptr;
            UnitTests::RecordingUartService* uart = nullptr;
            esp_err_t nvsInitializeResult = ESP_OK;

        protected:
            void BuildUtilitiesContext() override
            {
                auto& utilities = GetContext().GetUtilities();

                utilities.SetAlgorithm(
                    std::make_unique<M90::Algorithm::Algorithm>());
                utilities.SetMathUtilities(
                    std::make_unique<M90::Math::MathUtilities>());

                auto time = std::make_unique<UnitTests::TestTimeUtilities>();
                timeUtilities = time.get();
                utilities.SetTimeUtilities(std::move(time));

                auto recordingLog = std::make_unique<RecordingLog>();
                log = recordingLog.get();
                utilities.SetLog(std::move(recordingLog));

                auto recordingAssert =
                    std::make_unique<UnitTests::RecordingAssert>();
                assertion = recordingAssert.get();
                utilities.SetAssert(std::move(recordingAssert));

                utilities.SetContainerUtilities(
                    std::make_unique<M90::Container::ContainerUtilities>());

                auto recordingStrings =
                    std::make_unique<UnitTests::RecordingStringUtilities>(
                        *assertion);
                strings = recordingStrings.get();
                utilities.SetStringUtilities(std::move(recordingStrings));
            }

            void BuildServicesContext() override
            {
                M10::WindowsBuilder::BuildServicesContext();

                auto& services = GetContext().GetServices();

                auto rtos = std::make_unique<TestRtosService>(*assertion);
                rtosService = rtos.get();
                services.SetRtos(std::move(rtos));

                auto nvs = std::make_unique<TestNvsService>();
                nvs->initializeResult = nvsInitializeResult;
                nvsService = nvs.get();
                services.SetNvs(std::move(nvs));

                auto recordingUart =
                    std::make_unique<UnitTests::RecordingUartService>();
                uart = recordingUart.get();
                services.SetUart(std::move(recordingUart));
            }

            M00::WatchDog::RecoveryAction GetWatchDogRecoveryAction() override
            {
                return RecordRecovery;
            }

            M00::WatchDog::RestartAction
            GetWatchDogRestartAction() const override
            {
                return RecordRestart;
            }
        };

        std::vector<std::string> ExpectedStartOrder()
        {
            return
            {
                "Applications Task",
                "Diagnostics Task",
                "I2C Task",
                "Led Strips Task",
                "Passive Buzzer Task",
                "Seven Segments Displays Task",
                "SPI Task"
            };
        }
    }

    TEST(OrchestratorTest, InitializeBuildsContextValidatesSettingsAndInitializesNvs)
    {
        TestBuilder builder;
        M00::Orchestrator orchestrator(builder);

        EXPECT_NO_THROW(orchestrator.Initialize());
        ASSERT_NE(builder.assertion, nullptr);
        ASSERT_NE(builder.nvsService, nullptr);
        ASSERT_NE(builder.rtosService, nullptr);
        EXPECT_EQ(builder.assertion->failCalls, 0);
        EXPECT_EQ(builder.nvsService->initializeCalls, 1);
        EXPECT_EQ(builder.assertion->areUniqueCalls, 2);
        ASSERT_EQ(builder.assertion->uniqueSpans.size(), 2U);
        EXPECT_EQ(builder.assertion->uniqueSpans[0].size(), 25U);
        EXPECT_EQ(builder.assertion->uniqueSpans[1].size(), 16U);
        EXPECT_GE(builder.assertion->isEsp32PinCalls, 25);
        EXPECT_GE(builder.assertion->isBetweenCalls, 16);
        EXPECT_EQ(builder.rtosService->createdTaskNames.size(), 7U);
    }

    TEST(OrchestratorTest, InitializeLogsErrorWhenNvsInitializationFails)
    {
        TestBuilder builder;
        builder.nvsInitializeResult = ESP_FAIL;
        M00::Orchestrator orchestrator(builder);

        EXPECT_NO_THROW(orchestrator.Initialize());
        ASSERT_NE(builder.assertion, nullptr);
        ASSERT_NE(builder.nvsService, nullptr);
        ASSERT_NE(builder.log, nullptr);
        EXPECT_EQ(builder.assertion->failCalls, 0);
        EXPECT_EQ(builder.log->lastText, "NVS initialization failed");
        EXPECT_EQ(builder.log->lastLogLevel, M30::Types::ELogLevel::Error);
        EXPECT_EQ(builder.nvsService->initializeCalls, 1);
        EXPECT_EQ(builder.rtosService->createdTaskNames.size(), 7U);
    }

    TEST(OrchestratorTest, StartTasksStartsEveryTaskLogsAndResetsWatchdog)
    {
        TestBuilder builder;
        M00::Orchestrator orchestrator(builder);
        ASSERT_NO_THROW(orchestrator.Initialize());
        ASSERT_NE(builder.timeUtilities, nullptr);
        ASSERT_NE(builder.log, nullptr);
        ASSERT_NE(builder.uart, nullptr);
        ASSERT_NE(builder.rtosService, nullptr);

        const size_t entriesBefore = builder.log->entryNames.size();
        const size_t exitsBefore = builder.log->exitNames.size();
        builder.uart->sentData.clear();
        recoveredTasks.clear();

        builder.timeUtilities->now = std::chrono::microseconds{ 5'000'000 };
        auto& watchDog = builder.GetContext().GetDiagnosticsContext().GetWatchDog();
        watchDog.CheckTimeouts();
        ASSERT_EQ(builder.uart->sentData.size(), 7U);
        EXPECT_TRUE(recoveredTasks.empty());
        EXPECT_TRUE(restartedTasks.empty());
        builder.uart->sentData.clear();
        recoveredTasks.clear();
        restartedTasks.clear();

        orchestrator.StartTasks();

        EXPECT_EQ(builder.rtosService->startedTaskNames, ExpectedStartOrder());
        const std::vector<std::string> expectedCreated =
        {
            "Diagnostics Task",
            "I2C Task",
            "Led Strips Task",
            "Passive Buzzer Task",
            "Seven Segments Displays Task",
            "SPI Task",
            "Applications Task"
        };
        EXPECT_EQ(builder.rtosService->createdTaskNames.size(), 7U);
        for (const std::string& name : expectedCreated)
        {
            EXPECT_NE(
                std::find(
                    builder.rtosService->createdTaskNames.begin(),
                    builder.rtosService->createdTaskNames.end(),
                    name),
                builder.rtosService->createdTaskNames.end())
                << "Missing task: " << name;
        }

        ASSERT_EQ(builder.log->entryNames.size(), entriesBefore + 1);
        EXPECT_EQ(builder.log->entryNames.back(), "Orchestrator::StartTasks()");
        ASSERT_EQ(builder.log->exitNames.size(), exitsBefore + 1);
        EXPECT_EQ(builder.log->exitNames.back(), "Orchestrator::StartTasks()");

        builder.timeUtilities->now = std::chrono::microseconds{5'500'001};
        watchDog.CheckTimeouts();
        ASSERT_EQ(builder.uart->sentData.size(), 1U);
        std::string timeoutLine;
        for (const std::byte value : builder.uart->sentData[0])
        {
            timeoutLine.push_back(static_cast<char>(value));
        }
        EXPECT_NE(
            timeoutLine.find("LedStripsTask heartbeat timeout"),
            std::string::npos);
        EXPECT_TRUE(recoveredTasks.empty());
        EXPECT_TRUE(restartedTasks.empty());

        builder.uart->sentData.clear();
        builder.timeUtilities->now = std::chrono::microseconds{6'500'001};
        watchDog.CheckTimeouts();
        ASSERT_EQ(recoveredTasks.size(), 1U);
        EXPECT_EQ(recoveredTasks[0], M30::Types::ETaskId::LedStripsTask);
        EXPECT_TRUE(restartedTasks.empty());
    }
}
