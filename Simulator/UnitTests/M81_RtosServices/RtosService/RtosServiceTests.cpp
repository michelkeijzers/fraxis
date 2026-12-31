// @file RtosServiceTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M81_RtosServices/RtosService/IRtosService.hpp"
#include "../../../../main/M81_RtosServices/RtosService/RtosService.hpp"
#include "../../../../main/M81_RtosServices/RtosService/WindowsRtosService.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../../../main/M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "../../../../main/M81_RtosServices/RtosTask/RtosTask.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include <atomic>
#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <thread>

namespace M81::RtosServiceTests
{
    struct TaskProbe
    {
        std::atomic<int> calls{ 0 };
        std::atomic<int> value{ 0 };
        std::atomic<bool> finished{ false };
    };

    void StoreValue(void* param)
    {
        auto* probe = static_cast<TaskProbe*>(param);
        probe->value.store(42);
        probe->calls.fetch_add(1);
        probe->finished.store(true);
    }

    bool WaitUntilFinished(const TaskProbe& probe)
    {
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(2);
        while ((!probe.finished.load()) && (std::chrono::steady_clock::now() < deadline))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        return probe.finished.load();
    }

    class RtosServiceTest : public ::testing::Test
    {
    protected:
        M90::UnitTests::TestAssert assertion;
        M81::RtosService::WindowsRtosService implementation{ assertion };
        M81::RtosService::IRtosService& service = implementation;
    };

    TEST_F(RtosServiceTest, ExposesAssertThroughService)
    {
        M80::Service& baseService = implementation;
        EXPECT_EQ(&baseService.GetAssert(), &assertion);

        M81::RtosService::RtosService& base = implementation;
        EXPECT_EQ(&base.GetAssert(), &assertion);
    }

    TEST_F(RtosServiceTest, CreatesTaskThatRunsFunctionWithParameter)
    {
        TaskProbe probe;

        auto task = service.CreateTask(&StoreValue, "test", 1024, 1, 0, &probe);

        ASSERT_NE(task, nullptr);
        auto* baseTask = dynamic_cast<M81::RtosTask::RtosTask*>(task.get());
        ASSERT_NE(baseTask, nullptr);
        EXPECT_EQ(&baseTask->GetAssert(), &assertion);

        task->Start();
        ASSERT_TRUE(WaitUntilFinished(probe));
        EXPECT_EQ(probe.value.load(), 42);
        EXPECT_EQ(probe.calls.load(), 1);
    }

    TEST_F(RtosServiceTest, ReportsZeroHeapValuesOnWindows)
    {
        EXPECT_EQ(service.GetFreeHeapBytes(), 0u);
        EXPECT_EQ(service.GetMinimumFreeHeapBytes(), 0u);
        EXPECT_EQ(service.GetLargestFreeBlockBytes(), 0u);
    }

    TEST_F(RtosServiceTest, ReportsSimulatorPlatformInfoOnWindows)
    {
        const M81::RtosService::IRtosService::PlatformInfo info =
            service.GetPlatformInfo();
        EXPECT_EQ(std::string(info.chip), "Simulator");
        EXPECT_EQ(std::string(info.resetReason), "Unknown");
        EXPECT_EQ(std::string(info.version), "simulator");
        EXPECT_EQ(info.cpuMHz, 0u);
        EXPECT_FALSE(std::string(info.buildDate).empty());
        EXPECT_FALSE(std::string(info.buildTime).empty());
        EXPECT_FALSE(std::string(info.commit).empty());
        EXPECT_EQ(std::string(info.idfVersion), "none");
    }

    TEST_F(RtosServiceTest, CreatesQueueWithRequestedCapacityAndItemSize)
    {
        auto queueBase = service.CreateQueue(2, sizeof(uint32_t));

        ASSERT_NE(queueBase, nullptr);
        M80::Service& baseService = *queueBase;
        EXPECT_EQ(&baseService.GetAssert(), &assertion);

        auto* queue = static_cast<M81::RtosQueue::IRtosQueue*>(queueBase.get());
        ASSERT_NE(queue, nullptr);
        EXPECT_EQ(queue->MessagesWaiting(), 0u);
        EXPECT_EQ(queue->SpacesAvailable(), 2u);

        const uint32_t first = 0x01020304u;
        const uint32_t second = 0x05060708u;
        ASSERT_TRUE(queue->Send(&first, 0));
        ASSERT_TRUE(queue->Send(&second, 0));
        EXPECT_EQ(queue->SpacesAvailable(), 0u);

        uint32_t received = 0;
        ASSERT_TRUE(queue->Receive(&received, 0));
        EXPECT_EQ(received, first);
        ASSERT_TRUE(queue->Receive(&received, 0));
        EXPECT_EQ(received, second);
        EXPECT_EQ(queue->MessagesWaiting(), 0u);
    }
}
