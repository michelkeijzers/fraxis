// @file RtosTaskTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "../../../../main/M81_RtosServices/RtosTask/RtosTask.hpp"
#include "../../../../main/M81_RtosServices/RtosTask/WindowsRtosTask.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include <atomic>
#include <chrono>
#include <cstdint>
#include <thread>

namespace M81::RtosTaskTests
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

    class RtosTaskTest : public ::testing::Test
    {
    protected:
        M90::UnitTests::TestAssert assertion;
    };

    TEST_F(RtosTaskTest, ExposesAssertThroughService)
    {
        TaskProbe probe;
        M81::RtosTask::WindowsRtosTask task(assertion, &StoreValue, &probe);
        M80::Service& service = task;
        EXPECT_EQ(&service.GetAssert(), &assertion);

        M81::RtosTask::RtosTask& base = task;
        EXPECT_EQ(&base.GetAssert(), &assertion);
    }

    TEST_F(RtosTaskTest, StartsTaskFunctionWithParameter)
    {
        TaskProbe probe;
        M81::RtosTask::WindowsRtosTask task(assertion, &StoreValue, &probe);
        M81::RtosTask::IRtosTask& interface = task;

        interface.Start();

        ASSERT_TRUE(WaitUntilFinished(probe));
        EXPECT_EQ(probe.value.load(), 42);
        EXPECT_EQ(probe.calls.load(), 1);
    }

    TEST_F(RtosTaskTest, StartOnlyRunsTaskOnce)
    {
        TaskProbe probe;
        M81::RtosTask::WindowsRtosTask task(assertion, &StoreValue, &probe);

        task.Start();
        task.Start();

        ASSERT_TRUE(WaitUntilFinished(probe));
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        EXPECT_EQ(probe.calls.load(), 1);
    }

    TEST_F(RtosTaskTest, DelayTaskReturnsTrue)
    {
        TaskProbe probe;
        M81::RtosTask::WindowsRtosTask task(assertion, &StoreValue, &probe);

        EXPECT_TRUE(task.DelayTask(1));
    }

    TEST_F(RtosTaskTest, GetTaskTickCountIncreases)
    {
        TaskProbe probe;
        M81::RtosTask::WindowsRtosTask task(assertion, &StoreValue, &probe);

        const uint32_t first = task.GetTaskTickCount();
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
        const uint32_t second = task.GetTaskTickCount();

        EXPECT_GT(second, first);
    }

    TEST_F(RtosTaskTest, GetStackFreeBytesReturnsZeroOnWindows)
    {
        TaskProbe probe;
        M81::RtosTask::WindowsRtosTask task(assertion, &StoreValue, &probe);
        M81::RtosTask::IRtosTask& interface = task;

        EXPECT_EQ(task.GetStackFreeBytes(), 0u);
        EXPECT_EQ(interface.GetStackFreeBytes(), 0u);
    }
}
