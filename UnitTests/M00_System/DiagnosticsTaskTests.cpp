// @file DiagnosticsTaskTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "M00_System/DiagnosticsManager.hpp"
#include "M00_System/M00TestDoubles.hpp"
#include "M00_System/Queues/DiagnosticsQueueReader.hpp"
#include "M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "M00_System/Tasks/DiagnosticsTask.hpp"
#include "M00_System/WatchDog.hpp"
#include "M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "M80_Services/NvsService/HostNvsService.hpp"
#include "M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "M81_RtosServices/RtosService/IRtosService.hpp"
#include "M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "Mocks.hpp"
#include "TestFramework.hpp"

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace
{
    using std::chrono::microseconds;
    using Message = M30::Diagnostics::DiagnosticsQueue::Message;

    struct StopRunLoop
    {
    };

    class FakeRtosService final : public M81::RtosService::IRtosService
    {
    public:
        std::unique_ptr<M81::RtosTask::IRtosTask> CreateTask(
            TaskFunction_t,
            const char*,
            uint32_t,
            uint8_t,
            uint8_t,
            void*) override
        {
            return nullptr;
        }

        std::unique_ptr<M81::RtosQueue::RtosQueue> CreateQueue(
            uint32_t,
            uint32_t) override
        {
            return nullptr;
        }

        uint32_t GetFreeHeapBytes() override
        {
            ++freeHeapCalls;
            return freeHeap;
        }

        uint32_t GetMinimumFreeHeapBytes() override
        {
            ++minimumFreeHeapCalls;
            return minimumFreeHeap;
        }

        uint32_t GetLargestFreeBlockBytes() override
        {
            ++largestFreeBlockCalls;
            return largestFreeBlock;
        }

        PlatformInfo GetPlatformInfo() override
        {
            return { "TestChip", "PowerOn", "1.2.3", 240u,
                "Jan 1 2026", "12:00:00", "abc1234", "v5.4.1" };
        }

        uint32_t freeHeap = 0;
        uint32_t minimumFreeHeap = 0;
        uint32_t largestFreeBlock = 0;
        int freeHeapCalls = 0;
        int minimumFreeHeapCalls = 0;
        int largestFreeBlockCalls = 0;
    };

    class BoundedCapturingDiagnosticsRtosQueue final
        : public M81::RtosQueue::IRtosQueue
    {
    public:
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        explicit BoundedCapturingDiagnosticsRtosQueue(uint32_t capacity)
        : _capacity(capacity)
        {
        }

        bool Send(const void* itemToQueue, uint32_t) override
        {
            if (itemToQueue == nullptr || messages.size() >= _capacity)
            {
                ++dropped;
                return false;
            }
            const Message& message =
                *static_cast<const Message*>(itemToQueue);
            if (receivedAtFirstSend < 0)
            {
                receivedAtFirstSend = static_cast<int>(received);
            }
            messages.push_back(message);
            sent.push_back(message);
            return true;
        }

        bool Receive(void* item, uint32_t) override
        {
            if (item == nullptr || messages.empty())
            {
                if ((item != nullptr) && !refilled &&
                    (refillAfterReceived != 0u) &&
                    (received >= refillAfterReceived))
                {
                    refilled = true;
                    Message filler{};
                    filler.type = Message::EType::HeartBeat;
                    filler.heartBeat.header.taskId =
                        M30::Types::ETaskId::ApplicationsTask;
                    while (messages.size() <
                        static_cast<std::size_t>(_capacity))
                    {
                        messages.push_back(filler);
                    }
                }
                return false;
            }
            *static_cast<Message*>(item) = messages.front();
            messages.pop_front();
            ++received;
            return true;
        }

        bool Peek(void* item, uint32_t) override
        {
            if (item == nullptr || messages.empty())
            {
                return false;
            }
            *static_cast<Message*>(item) = messages.front();
            return true;
        }

        [[nodiscard]] uint32_t MessagesWaiting() const override
        {
            return static_cast<uint32_t>(messages.size());
        }

        [[nodiscard]] uint32_t SpacesAvailable() const override
        {
            return _capacity - MessagesWaiting();
        }

        std::deque<Message> messages;
        std::deque<Message> sent;
        uint32_t dropped = 0;
        uint32_t received = 0;
        int receivedAtFirstSend = -1;
        uint32_t refillAfterReceived = 0u;
        bool refilled = false;

    private:
        uint32_t _capacity;
    };

    class AdvancingRtosTask final : public M81::RtosTask::IRtosTask
    {
    public:
        AdvancingRtosTask(
            ut::MockTimeUtilities& time,
            int stopAtDelayCall)
        : _time(time),
          _stopAtDelayCall(stopAtDelayCall)
        {
        }

        void Start() override
        {
        }

        bool DelayTask(uint32_t) override
        {
            ++delayCalls;
            if (delayCalls >= _stopAtDelayCall)
            {
                throw StopRunLoop{};
            }
            _time.now += microseconds{ 500'000 };
            return true;
        }

        uint32_t GetTaskTickCount() override
        {
            return 0;
        }

        uint32_t GetStackFreeBytes() override
        {
            return 1536;
        }

    private:
        ut::MockTimeUtilities& _time;
        int _stopAtDelayCall;
        int delayCalls = 0;
    };

    struct BootQueueFixture
    {
        ut::MockAssert assertMock;
        ut::MockLog logMock;
        ut::MockStringUtilities stringUtilities;
        BoundedCapturingDiagnosticsRtosQueue rtosQueue{ 64u };
        M30::Diagnostics::DiagnosticsQueue queue{ rtosQueue };
        M00::Queues::DiagnosticsQueueWriter writer{
            queue, assertMock, logMock, stringUtilities };
        ut::MockTimeUtilities time;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager{ assertMock, stringUtilities, uart };
        M00::WatchDog watchDog{ manager, writer, time, assertMock };
        M00::Queues::DiagnosticsQueueReader reader{
            queue, watchDog, manager, assertMock, logMock, stringUtilities };
        FakeRtosService rtosService;
        M00::Tasks::DiagnosticsTask task;

        BootQueueFixture()
        : task(
            watchDog,
            reader,
            writer,
            rtosService,
            time,
            uart,
            assertMock,
            logMock)
        {
        }
    };

    class StubNvsStatsService final : public M80::NvsService::HostNvsService
    {
      public:
        explicit StubNvsStatsService(M90::Assert::IAssert &assert)
            : HostNvsService(assert)
        {
        }

        static constexpr uint32_t USED_ENTRIES = 3U;
        static constexpr uint32_t FREE_ENTRIES = 4U;
        static constexpr uint32_t TOTAL_ENTRIES = 7U;

        bool GetStats(M80::NvsService::NvsStats &stats) override
        {
            stats.usedEntries = USED_ENTRIES;
            stats.freeEntries = FREE_ENTRIES;
            stats.totalEntries = TOTAL_ENTRIES;
            return true;
        }
    };

    struct DiagnosticsTaskFixture
    {
        ut::MockAssert assertMock;
        ut::MockLog logMock;
        ut::MockStringUtilities stringUtilities;
        ut::CapturingDiagnosticsRtosQueue rtosQueue;
        M30::Diagnostics::DiagnosticsQueue queue{ rtosQueue };
        M00::Queues::DiagnosticsQueueWriter writer{
            queue, assertMock, logMock, stringUtilities };
        ut::MockTimeUtilities time;
        ut::MockUartService uart;
        M00::DiagnosticsManager manager{ assertMock, stringUtilities, uart };
        M00::WatchDog watchDog{ manager, writer, time, assertMock };
        M00::Queues::DiagnosticsQueueReader reader{
            queue, watchDog, manager, assertMock, logMock, stringUtilities };
        FakeRtosService rtosService;
        M00::Tasks::DiagnosticsTask task;

        explicit DiagnosticsTaskFixture(
            M80::NvsService::INvsService *nvsService = nullptr)
            : task(watchDog, reader, writer, rtosService, time, uart,
                   assertMock, logMock, nvsService)
        {
        }
    };

    template <typename Fixture>
    void RunTaskUntilStop(
        Fixture& fixture,
        int stopAtDelayCall)
    {
        auto rtosTask = std::make_unique<AdvancingRtosTask>(
            fixture.time, stopAtDelayCall);
        fixture.task.SetRtosTask(std::move(rtosTask));

        bool stopped = false;
        try
        {
            fixture.task.Run();
        }
        catch (const StopRunLoop&)
        {
            stopped = true;
        }
        CHECK(stopped);
    }

    TEST(M00DiagnosticsTask, MemoryDataIntervalConstantMatchesDesign)
    {
        CHECK_EQ(
            M00::Tasks::DiagnosticsTask::MEMORY_DATA_INTERVAL_US.count(),
            1'000'000);
    }

    TEST(M00DiagnosticsTask, RunSendsMemoryDataOncePerSecond)
    {
        DiagnosticsTaskFixture fixture;
        fixture.rtosService.freeHeap = 12345;
        fixture.rtosService.minimumFreeHeap = 10000;
        fixture.rtosService.largestFreeBlock = 4096;
        RunTaskUntilStop(fixture, 5);

        int memoryMessages = 0;
        std::vector<microseconds> timeStamps;
        for (const Message& message : fixture.rtosQueue.sent)
        {
            if (message.type != Message::EType::MemoryData)
            {
                continue;
            }
            ++memoryMessages;
            timeStamps.push_back(message.memoryData.header.timeStamp);
            CHECK(message.memoryData.header.taskId == M30::Types::ETaskId::System);
            CHECK_EQ(message.memoryData.heapFree, 12345u);
            CHECK_EQ(message.memoryData.heapMinFree, 10000u);
            CHECK_EQ(message.memoryData.largestFreeBlock, 4096u);
        }
        CHECK_EQ(memoryMessages, 2);
        CHECK_EQ(timeStamps.size(), 2u);
        CHECK(timeStamps[0] == microseconds{ 1'000'000 });
        CHECK(timeStamps[1] == microseconds{ 2'000'000 });
        CHECK_EQ(fixture.rtosService.freeHeapCalls, 2);
        CHECK_EQ(fixture.rtosService.minimumFreeHeapCalls, 2);
        CHECK_EQ(fixture.rtosService.largestFreeBlockCalls, 2);
    }

    TEST(M00DiagnosticsTask, RunSendsBootInfoOnce)
    {
        DiagnosticsTaskFixture fixture;
        RunTaskUntilStop(fixture, 1);

        std::vector<std::pair<std::string, std::string>> facts;
        for (const Message& message : fixture.rtosQueue.sent)
        {
            if (message.type != Message::EType::Info)
            {
                continue;
            }
            CHECK(message.info.header.taskId == M30::Types::ETaskId::System);
            CHECK(message.info.header.timeStamp == microseconds{ 0 });
            facts.emplace_back(
                message.info.key.data(), message.info.value.data());
        }
        CHECK_EQ(facts.size(), 8u);
        CHECK(facts[0] == std::make_pair(std::string("chip"), std::string("TestChip")));
        CHECK(facts[1] == std::make_pair(std::string("reset"), std::string("PowerOn")));
        CHECK(facts[2] == std::make_pair(std::string("version"), std::string("1.2.3")));
        CHECK(facts[3] == std::make_pair(std::string("cpuMHz"), std::string("240")));
        CHECK(facts[4] == std::make_pair(std::string("buildDate"), std::string("Jan 1 2026")));
        CHECK(facts[5] == std::make_pair(std::string("buildTime"), std::string("12:00:00")));
        CHECK(facts[6] == std::make_pair(std::string("commit"), std::string("abc1234")));
        CHECK(facts[7] == std::make_pair(std::string("idf"), std::string("v5.4.1")));
    }

    TEST(M00DiagnosticsTask, RunSendsNvsInfoWhenAvailable)
    {
        ut::MockAssert nvsAssert;
        StubNvsStatsService nvsService{nvsAssert};
        DiagnosticsTaskFixture fixture(&nvsService);
        RunTaskUntilStop(fixture, 1);

        std::vector<std::pair<std::string, std::string>> facts;
        for (const Message &message : fixture.rtosQueue.sent)
        {
            if (message.type != Message::EType::Info)
            {
                continue;
            }
            // NOLINTBEGIN(cppcoreguidelines-pro-type-union-access)
            facts.emplace_back(message.info.key.data(),
                               message.info.value.data());
            // NOLINTEND(cppcoreguidelines-pro-type-union-access)
        }
        CHECK_EQ(facts.size(), 10U);
        CHECK(facts[8] ==
              std::make_pair(std::string("nvsFree"), std::string("4")));
        CHECK(facts[9] ==
              std::make_pair(std::string("nvsTotal"), std::string("7")));
    }

    TEST(M00DiagnosticsTask, RunSendsRegisteredTaskInfoAtBoot)
    {
        DiagnosticsTaskFixture fixture;
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            { "I2CO", 100 }
        };
        fixture.watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::I2cTask, 3, 1, 4096, queues);
        RunTaskUntilStop(fixture, 1);

        std::vector<std::pair<std::string, std::string>> facts;
        for (const Message& message : fixture.rtosQueue.sent)
        {
            if ((message.type != Message::EType::Info) ||
                (message.info.header.taskId != M30::Types::ETaskId::I2cTask))
            {
                continue;
            }
            CHECK(message.info.header.timeStamp == microseconds{ 0 });
            facts.emplace_back(
                message.info.key.data(), message.info.value.data());
        }
        CHECK_EQ(facts.size(), 4u);
        CHECK(facts[0].first == "priority");
        CHECK(facts[0].second == "3");
        CHECK(facts[1].first == "core");
        CHECK(facts[1].second == "1");
        CHECK(facts[2].first == "stackTotal");
        CHECK(facts[2].second == "4096");
        CHECK(facts[3].first == "queue");
        CHECK(facts[3].second == "I2CO,100");
    }

    TEST(M00DiagnosticsTask, RunResendsInfoFactsOnRequest)
    {
        DiagnosticsTaskFixture fixture;
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            { "I2CO", 100 }
        };
        fixture.watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::I2cTask, 3, 1, 4096, queues);
        fixture.uart.SetReceivedText("#X\n#Y\n");
        RunTaskUntilStop(fixture, 1);

        std::vector<std::string> keys;
        for (const Message& message : fixture.rtosQueue.sent)
        {
            if (message.type == Message::EType::Info)
            {
                keys.emplace_back(message.info.key.data());
            }
        }
        CHECK_EQ(keys.size(), 24u);
        CHECK(keys[0] == "chip");
        CHECK(keys[12] == "chip");
        CHECK(keys[23] == "queue");
        CHECK_EQ(fixture.assertMock.failCalls, 0);
    }

    TEST(M00DiagnosticsTask, RunDrainsQueueBeforeResendingInfoFactsOnRequest)
    {
        BootQueueFixture fixture;
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            { "I2CO", 100 }
        };
        fixture.watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::I2cTask, 3, 1, 4096, queues);
        fixture.rtosQueue.refillAfterReceived = 12u;
        fixture.uart.SetReceivedText("#Y\n");

        RunTaskUntilStop(fixture, 1);

        int infoMessages = 0;
        for (const Message& message : fixture.rtosQueue.sent)
        {
            if (message.type == Message::EType::Info)
            {
                ++infoMessages;
            }
        }
        CHECK_EQ(infoMessages, 24);
        CHECK(fixture.rtosQueue.refilled);
        CHECK_EQ(fixture.rtosQueue.dropped, 0u);
        CHECK_EQ(fixture.assertMock.failCalls, 0);
    }

    TEST(M00DiagnosticsTask, RunDrainsStartupMessagesBeforeSendingBootFacts)
    {
        BootQueueFixture fixture;
        const M00::WatchDog::TaskQueueInfo applicationsQueues[] =
        {
            { "I2CI", 25 },
            { "SPII", 25 }
        };
        const M00::WatchDog::TaskQueueInfo diagnosticsQueues[] =
        {
            { "DIAG", 64 }
        };
        const M00::WatchDog::TaskQueueInfo i2cQueues[] =
        {
            { "I2CO", 100 }
        };
        const M00::WatchDog::TaskQueueInfo ledStripsQueues[] =
        {
            { "LED", 1000 }
        };
        const M00::WatchDog::TaskQueueInfo passiveBuzzerQueues[] =
        {
            { "BUZ", 10 }
        };
        const M00::WatchDog::TaskQueueInfo sevenSegmentsQueues[] =
        {
            { "SEG", 100 }
        };
        const M00::WatchDog::TaskQueueInfo spiQueues[] =
        {
            { "SPIO", 100 }
        };
        fixture.watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::ApplicationsTask, 3, 1, 16384,
            applicationsQueues);
        fixture.watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::DiagnosticsTask, 3, 1, 4096,
            diagnosticsQueues);
        fixture.watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::I2cTask, 3, 1, 4096, i2cQueues);
        fixture.watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::LedStripsTask, 3, 1, 4096,
            ledStripsQueues);
        fixture.watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::PassiveBuzzerTask, 3, 1, 4096,
            passiveBuzzerQueues);
        fixture.watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::SevenSegmentsDisplaysTask, 3, 1, 4096,
            sevenSegmentsQueues);
        fixture.watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::SpiTask, 3, 1, 4096, spiQueues);

        for (int index = 0; index < 64; ++index)
        {
            Message startup{};
            startup.type = Message::EType::LogEntry;
            startup.logEntry.header.taskId = M30::Types::ETaskId::System;
            startup.logEntry.header.timeStamp = microseconds{ 0 };
            startup.logEntry.logLevel = M30::Types::ELogLevel::Info;
            std::snprintf(
                startup.logEntry.text.data(), startup.logEntry.text.size(),
                "startup %d", index);
            fixture.rtosQueue.messages.push_back(startup);
        }

        RunTaskUntilStop(fixture, 1);

        CHECK_EQ(fixture.rtosQueue.dropped, 0u);
        CHECK_EQ(fixture.rtosQueue.receivedAtFirstSend, 64);
        int infoMessages = 0;
        for (const Message& message : fixture.rtosQueue.sent)
        {
            if (message.type == Message::EType::Info)
            {
                ++infoMessages;
            }
        }
        CHECK_EQ(infoMessages, 37);
    }

    TEST(M00DiagnosticsTask, RunSendsDiagnosticsQueueDataOncePerSecond)
    {
        DiagnosticsTaskFixture fixture;
        RunTaskUntilStop(fixture, 5);

        int queueMessages = 0;
        for (const Message& message : fixture.rtosQueue.sent)
        {
            if (message.type != Message::EType::QueueData)
            {
                continue;
            }
            ++queueMessages;
            CHECK(message.queueData.header.taskId ==
                M30::Types::ETaskId::DiagnosticsTask);
            CHECK(std::string(message.queueData.queueName.data()) == "DIAG");
            CHECK_EQ(message.queueData.capacity, 64u);
            CHECK_EQ(message.queueData.dropped, 0u);
        }
        CHECK_EQ(queueMessages, 2);
    }

    TEST(M00DiagnosticsTask, RunDoesNotSendMemoryDataBeforeFirstSecond)
    {
        DiagnosticsTaskFixture fixture;
        RunTaskUntilStop(fixture, 1);

        for (const Message& message : fixture.rtosQueue.sent)
        {
            CHECK(message.type != Message::EType::MemoryData);
        }
        CHECK_EQ(fixture.rtosService.freeHeapCalls, 0);
    }
}
