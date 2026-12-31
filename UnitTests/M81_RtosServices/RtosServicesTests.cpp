// @file RtosServicesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "M81_RtosServices/RtosService/RtosService.hpp"
#include "M81_RtosServices/RtosTask/RtosTask.hpp"

namespace
{
    // The RTOS base classes are abstract (they do not implement the RTOS
    // interface). Minimal subclasses are used to test the base behavior.
    class TestRtosQueue final : public M81::RtosQueue::RtosQueue
    {
    public:
        using M81::RtosQueue::RtosQueue::RtosQueue;

        bool Send(const void* /*itemToQueue*/, uint32_t /*msToWait*/) override
        {
            ++sendCalls;
            return true;
        }

        bool Receive(void* /*item*/, uint32_t /*msToWait*/) override
        {
            return true;
        }

        bool Peek(void* /*item*/, uint32_t /*ticksToWait*/) override
        {
            return true;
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
    };

    class TestRtosService final : public M81::RtosService::RtosService
    {
    public:
        using M81::RtosService::RtosService::RtosService;

        std::unique_ptr<M81::RtosTask::IRtosTask> CreateTask(
            TaskFunction_t /*function*/,
            const char* /*name*/,
            uint32_t /*stackSize*/,
            uint8_t /*priority*/,
            uint8_t /*coreId*/,
            void* /*parameter*/) override
        {
            return nullptr;
        }

        std::unique_ptr<M81::RtosQueue::RtosQueue> CreateQueue(
            uint32_t /*length*/,
            uint32_t /*itemSize*/) override
        {
            return nullptr;
        }

        uint32_t GetFreeHeapBytes() override
        {
            return 0;
        }

        uint32_t GetMinimumFreeHeapBytes() override
        {
            return 0;
        }

        uint32_t GetLargestFreeBlockBytes() override
        {
            return 0;
        }

        PlatformInfo GetPlatformInfo() override
        {
            return { "Test", "Unknown", "test", 0u,
                "Jan 1 2026", "12:00:00", "unknown", "none" };
        }
    };

    class TestRtosTask final : public M81::RtosTask::RtosTask
    {
    public:
        using M81::RtosTask::RtosTask::RtosTask;

        void Start() override
        {
        }

        bool DelayTask(uint32_t /*msToWait*/) override
        {
            return true;
        }

        [[nodiscard]] uint32_t GetTaskTickCount() override
        {
            return 0;
        }

        [[nodiscard]] uint32_t GetStackFreeBytes() override
        {
            return 0;
        }
    };

    TEST(M81RtosQueue, GetAssertReturnsConstructorArgument)
    {
        ut::MockAssert assertMock;
        TestRtosQueue rtosQueue(assertMock);
        CHECK(&rtosQueue.GetAssert() == &assertMock);
    }

    TEST(M81RtosQueue, ImplementsRtosQueueInterface)
    {
        ut::MockAssert assertMock;
        TestRtosQueue rtosQueue(assertMock);
        M81::RtosQueue::IRtosQueue& interface = rtosQueue;
        CHECK_EQ(interface.MessagesWaiting(), 0u);
        CHECK(interface.SpacesAvailable() == 0u);
        uint8_t item = 0;
        CHECK(interface.Send(&item, 0));
        CHECK_EQ(rtosQueue.sendCalls, 1);
    }

    TEST(M81RtosQueue, IsAM80Service)
    {
        ut::MockAssert assertMock;
        TestRtosQueue rtosQueue(assertMock);
        M80::Service& service = rtosQueue;
        CHECK(&service.GetAssert() == &assertMock);
    }

    TEST(M81RtosService, GetAssertReturnsConstructorArgument)
    {
        ut::MockAssert assertMock;
        TestRtosService rtosService(assertMock);
        CHECK(&rtosService.GetAssert() == &assertMock);
    }

    TEST(M81RtosService, IsAM80Service)
    {
        ut::MockAssert assertMock;
        TestRtosService rtosService(assertMock);
        M80::Service& service = rtosService;
        CHECK(&service.GetAssert() == &assertMock);
    }

    TEST(M81RtosTask, GetAssertReturnsConstructorArgument)
    {
        ut::MockAssert assertMock;
        TestRtosTask rtosTask(assertMock);
        CHECK(&rtosTask.GetAssert() == &assertMock);
    }

    TEST(M81RtosTask, IsAM80Service)
    {
        ut::MockAssert assertMock;
        TestRtosTask rtosTask(assertMock);
        M80::Service& service = rtosTask;
        CHECK(&service.GetAssert() == &assertMock);
    }
}
