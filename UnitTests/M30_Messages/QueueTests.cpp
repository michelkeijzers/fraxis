// @file QueueTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "Mocks.hpp"
#include "M30_Messages/Queue.hpp"
#include "M30_Messages/QueueProcessor.hpp"
#include "M30_Messages/I2s/I2sInputQueue.hpp"
#include "M30_Messages/I2s/I2sOutputQueue.hpp"
#include "M30_Messages/LedStrips/LedStripsQueue.hpp"

namespace
{
    TEST(M30Queue, GetRtosQueueReturnsConstructorArgument)
    {
        ut::MockRtosQueue rtosQueue;
        M30::Queue queue(rtosQueue);
        CHECK(&queue.GetRtosQueue() == &rtosQueue);
    }

    TEST(M30LedStripsQueue, InheritsFromQueue)
    {
        ut::MockRtosQueue rtosQueue;
        M30::LedStrips::LedStripsQueue queue(rtosQueue);
        M30::Queue& base = queue;
        CHECK(&base.GetRtosQueue() == &rtosQueue);
    }

    TEST(M30I2sQueues, InheritFromQueue)
    {
        ut::MockRtosQueue rtosQueue;
        I2sInputQueue inputQueue(rtosQueue);
        M30::Queue& inputBase = inputQueue;
        CHECK(&inputBase.GetRtosQueue() == &rtosQueue);

        I2sOutputQueue outputQueue(rtosQueue);
        M30::Queue& outputBase = outputQueue;
        CHECK(&outputBase.GetRtosQueue() == &rtosQueue);
    }

    TEST(M30LedStripsQueue, ConstantsMatchMessageLayout)
    {
        using Message = M30::LedStrips::LedStripsQueue::Message;
        CHECK_EQ(M30::LedStrips::LedStripsQueue::MESSAGE_QUEUE_LENGTH, 1000);
        CHECK_EQ(M30::LedStrips::LedStripsQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(Message)));
    }

    TEST(M30QueueProcessor, SetQueueAndGetQueueReturnSameQueue)
    {
        ut::MockAssert assertMock;
        ut::MockLog logMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockRtosQueue rtosQueue;

        M30::QueueProcessor processor(assertMock, logMock, stringUtilities);
        M30::Queue queue(rtosQueue);

        processor.SetQueue(queue);
        CHECK(&processor.GetQueue() == &queue);
    }

    TEST(M30QueueProcessor, AccessorsReturnConstructorArguments)
    {
        ut::MockAssert assertMock;
        ut::MockLog logMock;
        ut::MockStringUtilities stringUtilities;

        M30::QueueProcessor processor(assertMock, logMock, stringUtilities);
        CHECK(&processor.GetAssert() == &assertMock);
        CHECK(&processor.GetLog() == &logMock);
        CHECK(&processor.GetStringUtilities() == &stringUtilities);
    }

    TEST(M30QueueProcessor, SendMessageReturnsQueueResult)
    {
        ut::MockAssert assertMock;
        ut::MockLog logMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockRtosQueue rtosQueue;
        M30::QueueProcessor processor(assertMock, logMock, stringUtilities);
        M30::Queue queue(rtosQueue);
        processor.SetQueue(queue);
        const uint32_t message = 1;

        CHECK(processor.SendMessage(&message));
        rtosQueue.sendResult = false;
        CHECK(!processor.SendMessage(&message));
        CHECK_EQ(rtosQueue.sendCalls, 2);
    }

    TEST(M30QueueProcessor, SendMessageOrCountDropCountsFailedSends)
    {
        ut::MockAssert assertMock;
        ut::MockLog logMock;
        ut::MockStringUtilities stringUtilities;
        ut::MockRtosQueue rtosQueue;
        M30::QueueProcessor processor(assertMock, logMock, stringUtilities);
        M30::Queue queue(rtosQueue);
        processor.SetQueue(queue);
        const uint32_t message = 1;

        CHECK_EQ(processor.GetDroppedMessageCount(), 0u);
        processor.SendMessageOrCountDrop(&message);
        CHECK_EQ(processor.GetDroppedMessageCount(), 0u);

        rtosQueue.sendResult = false;
        processor.SendMessageOrCountDrop(&message);
        processor.SendMessageOrCountDrop(&message);
        CHECK_EQ(processor.GetDroppedMessageCount(), 2u);
    }
}
