// @file RtosQueueTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/WindowsRtosQueue.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include <atomic>
#include <chrono>
#include <cstdint>
#include <thread>

namespace M81::RtosQueueTests
{
    class RtosQueueTest : public ::testing::Test
    {
    protected:
        static constexpr uint32_t Capacity = 3;

        M90::UnitTests::TestAssert assertion;
        M81::RtosQueue::WindowsRtosQueue implementation{ assertion, Capacity, sizeof(uint32_t) };
        M81::RtosQueue::IRtosQueue& queue = implementation;
    };

    TEST_F(RtosQueueTest, ExposesAssertThroughService)
    {
        M80::Service& service = implementation;
        EXPECT_EQ(&service.GetAssert(), &assertion);

        M81::RtosQueue::RtosQueue& base = implementation;
        EXPECT_EQ(&base.GetAssert(), &assertion);
    }

    TEST_F(RtosQueueTest, StartsEmpty)
    {
        EXPECT_EQ(queue.MessagesWaiting(), 0u);
        EXPECT_EQ(queue.SpacesAvailable(), Capacity);

        uint32_t item = 0;
        EXPECT_FALSE(queue.Receive(&item, 0));
        EXPECT_FALSE(queue.Peek(&item, 0));
    }

    TEST_F(RtosQueueTest, SendStoresItemsInFifoOrder)
    {
        const uint32_t first = 0x11223344u;
        const uint32_t second = 0x55667788u;

        ASSERT_TRUE(queue.Send(&first, 0));
        ASSERT_TRUE(queue.Send(&second, 0));
        EXPECT_EQ(queue.MessagesWaiting(), 2u);
        EXPECT_EQ(queue.SpacesAvailable(), 1u);

        uint32_t peeked = 0;
        ASSERT_TRUE(queue.Peek(&peeked, 0));
        EXPECT_EQ(peeked, first);
        EXPECT_EQ(queue.MessagesWaiting(), 2u);

        uint32_t received = 0;
        ASSERT_TRUE(queue.Receive(&received, 0));
        EXPECT_EQ(received, first);
        ASSERT_TRUE(queue.Receive(&received, 0));
        EXPECT_EQ(received, second);
        EXPECT_EQ(queue.MessagesWaiting(), 0u);
        EXPECT_EQ(queue.SpacesAvailable(), Capacity);
    }

    TEST_F(RtosQueueTest, RejectsSendWhenQueueIsFull)
    {
        const uint32_t values[Capacity] = { 1u, 2u, 3u };
        for (const uint32_t value : values)
        {
            ASSERT_TRUE(queue.Send(&value, 0));
        }
        EXPECT_EQ(queue.SpacesAvailable(), 0u);

        const uint32_t extra = 4u;
        EXPECT_FALSE(queue.Send(&extra, 0));
        EXPECT_EQ(queue.MessagesWaiting(), Capacity);

        uint32_t received = 0;
        ASSERT_TRUE(queue.Receive(&received, 0));
        EXPECT_TRUE(queue.Send(&extra, 0));
        EXPECT_EQ(queue.MessagesWaiting(), Capacity);
    }

    TEST_F(RtosQueueTest, RejectsSendAfterTimeout)
    {
        const uint32_t values[Capacity] = { 10u, 20u, 30u };
        for (const uint32_t value : values)
        {
            ASSERT_TRUE(queue.Send(&value, 0));
        }

        const uint32_t extra = 40u;
        EXPECT_FALSE(queue.Send(&extra, 1));
        EXPECT_EQ(queue.MessagesWaiting(), Capacity);
    }

    TEST_F(RtosQueueTest, RejectsReceiveAndPeekAfterTimeoutWhenEmpty)
    {
        uint32_t item = 0;
        EXPECT_FALSE(queue.Receive(&item, 1));
        EXPECT_FALSE(queue.Peek(&item, 1));
    }

    TEST_F(RtosQueueTest, ReceiveWakesSenderWaitingForSpace)
    {
        const uint32_t values[Capacity] = { 1u, 2u, 3u };
        for (const uint32_t value : values)
        {
            ASSERT_TRUE(queue.Send(&value, 0));
        }

        const uint32_t extra = 4u;
        std::atomic<bool> sendResult{ false };
        std::thread sender([&] { sendResult = queue.Send(&extra, 1000); });
        std::this_thread::sleep_for(std::chrono::milliseconds(50));

        uint32_t received = 0;
        ASSERT_TRUE(queue.Receive(&received, 0));
        EXPECT_EQ(received, 1u);
        sender.join();

        EXPECT_TRUE(sendResult.load());
        EXPECT_EQ(queue.MessagesWaiting(), Capacity);
    }
}
