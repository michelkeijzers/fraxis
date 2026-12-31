// @file TaskTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M90_Utilities/Task/Task.hpp"
#include "../TestDoubles.hpp"
#include <memory>
#include <utility>

namespace M90::TaskTests
{
    class MockRtosTask : public M81::RtosTask::IRtosTask
    {
    public:
        void Start() override {}
        bool DelayTask(uint32_t) override { return false; }
        uint32_t GetTaskTickCount() override { return 0; }
        uint32_t GetStackFreeBytes() override { return 0; }
    };

    class TestTask : public M90::Task::Task
    {
    public:
        TestTask(M90::Assert::IAssert& assertion, M90::Log::ILog& log)
            : M90::Task::Task(assertion, log)
        {}

        void Initialize() override {}
        void Run() override {}

        M90::Assert::IAssert& Assertion() const { return GetAssert(); }
        M90::Log::ILog& Logger() const { return GetLog(); }
    };

    TEST(TaskTest, StoresInjectedInterfacesAndRtosTask)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        TestTask task(assertion, log);
        std::unique_ptr<MockRtosTask> rtosTask = std::make_unique<MockRtosTask>();
        MockRtosTask* rtosTaskPtr = rtosTask.get();

        EXPECT_EQ(&task.Assertion(), &assertion);
        EXPECT_EQ(&task.Logger(), &log);
        task.SetRtosTask(std::move(rtosTask));
        EXPECT_EQ(&task.GetRtosTask(), rtosTaskPtr);
    }
}
