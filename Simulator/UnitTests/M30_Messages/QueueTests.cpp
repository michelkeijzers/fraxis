// @file QueueTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../../main/M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../../main/M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../../main/M30_Messages/I2s/I2sInputQueue.hpp"
#include "../../../main/M30_Messages/I2s/I2sOutputQueue.hpp"
#include "../../../main/M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../../main/M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../../main/M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../../main/M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../../main/M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../../main/M30_Messages/QueueProcessor.hpp"
#include "../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M90_Utilities/TestDoubles.hpp"

namespace M30::QueueTests
{
    class TestRtosQueue final : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void*, uint32_t) override
        {
            ++sendCalls;
            return true;
        }

        bool Receive(void*, uint32_t) override
        {
            ++receiveCalls;
            return true;
        }

        bool Peek(void*, uint32_t) override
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
        int receiveCalls = 0;
    };

    TEST(QueueTest, GetRtosQueueReturnsConstructorArgument)
    {
        TestRtosQueue rtosQueue;
        M30::Queue queue(rtosQueue);
        EXPECT_EQ(&queue.GetRtosQueue(), &rtosQueue);
    }

    TEST(QueueTest, AllDerivedQueuesInheritFromQueue)
    {
        TestRtosQueue rtosQueue;

        M30::LedStrips::LedStripsQueue ledStrips(rtosQueue);
        M30::Queue& ledStripsBase = ledStrips;
        EXPECT_EQ(&ledStripsBase.GetRtosQueue(), &rtosQueue);

        M30::Diagnostics::DiagnosticsQueue diagnostics(rtosQueue);
        M30::Queue& diagnosticsBase = diagnostics;
        EXPECT_EQ(&diagnosticsBase.GetRtosQueue(), &rtosQueue);

        M30::I2c::I2cInputQueue i2cInput(rtosQueue);
        M30::Queue& i2cInputBase = i2cInput;
        EXPECT_EQ(&i2cInputBase.GetRtosQueue(), &rtosQueue);

        M30::I2c::I2cOutputQueue i2cOutput(rtosQueue);
        M30::Queue& i2cOutputBase = i2cOutput;
        EXPECT_EQ(&i2cOutputBase.GetRtosQueue(), &rtosQueue);

        I2sInputQueue i2sInput(rtosQueue);
        M30::Queue& i2sInputBase = i2sInput;
        EXPECT_EQ(&i2sInputBase.GetRtosQueue(), &rtosQueue);

        I2sOutputQueue i2sOutput(rtosQueue);
        M30::Queue& i2sOutputBase = i2sOutput;
        EXPECT_EQ(&i2sOutputBase.GetRtosQueue(), &rtosQueue);

        M30::PassiveBuzzer::PassiveBuzzerQueue passiveBuzzer(rtosQueue);
        M30::Queue& passiveBuzzerBase = passiveBuzzer;
        EXPECT_EQ(&passiveBuzzerBase.GetRtosQueue(), &rtosQueue);

        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue sevenSegments(rtosQueue);
        M30::Queue& sevenSegmentsBase = sevenSegments;
        EXPECT_EQ(&sevenSegmentsBase.GetRtosQueue(), &rtosQueue);

        M30::Spi::SpiInputQueue spiInput(rtosQueue);
        M30::Queue& spiInputBase = spiInput;
        EXPECT_EQ(&spiInputBase.GetRtosQueue(), &rtosQueue);

        M30::Spi::SpiOutputQueue spiOutput(rtosQueue);
        M30::Queue& spiOutputBase = spiOutput;
        EXPECT_EQ(&spiOutputBase.GetRtosQueue(), &rtosQueue);
    }

    TEST(QueueTest, QueueLengthsMatchConfiguredCapacity)
    {
        EXPECT_EQ(M30::LedStrips::LedStripsQueue::MESSAGE_QUEUE_LENGTH, 1000u);
        EXPECT_EQ(M30::Diagnostics::DiagnosticsQueue::MESSAGE_QUEUE_LENGTH, 1000u);
        EXPECT_EQ(M30::I2c::I2cInputQueue::MESSAGE_QUEUE_LENGTH, 25u);
        EXPECT_EQ(M30::I2c::I2cOutputQueue::MESSAGE_QUEUE_LENGTH, 100u);
        EXPECT_EQ(I2sInputQueue::MESSAGE_QUEUE_LENGTH, 100u);
        EXPECT_EQ(I2sOutputQueue::MESSAGE_QUEUE_LENGTH, 100u);
        EXPECT_EQ(M30::PassiveBuzzer::PassiveBuzzerQueue::MESSAGE_QUEUE_LENGTH, 10u);
        EXPECT_EQ(M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::MESSAGE_QUEUE_LENGTH,
            100u);
        EXPECT_EQ(M30::Spi::SpiInputQueue::MESSAGE_QUEUE_LENGTH, 25u);
        EXPECT_EQ(M30::Spi::SpiOutputQueue::MESSAGE_QUEUE_LENGTH, 100u);
    }

    TEST(QueueProcessorTest, SetQueueAndGetQueueReturnSameQueue)
    {
        M90::UnitTests::TestAssert assertMock;
        M90::UnitTests::TestLog logMock;
        M90::String::StringUtilities stringUtilities{ assertMock };
        TestRtosQueue rtosQueue;

        M30::QueueProcessor processor(assertMock, logMock, stringUtilities);
        M30::Queue queue(rtosQueue);

        processor.SetQueue(queue);
        EXPECT_EQ(&processor.GetQueue(), &queue);
    }

    TEST(QueueProcessorTest, SetQueueReplacesPreviousQueue)
    {
        M90::UnitTests::TestAssert assertMock;
        M90::UnitTests::TestLog logMock;
        M90::String::StringUtilities stringUtilities{ assertMock };
        TestRtosQueue rtosQueue;

        M30::QueueProcessor processor(assertMock, logMock, stringUtilities);
        M30::Queue firstQueue(rtosQueue);
        M30::Queue secondQueue(rtosQueue);

        processor.SetQueue(firstQueue);
        EXPECT_EQ(&processor.GetQueue(), &firstQueue);
        processor.SetQueue(secondQueue);
        EXPECT_EQ(&processor.GetQueue(), &secondQueue);
    }

    TEST(QueueProcessorTest, AccessorsReturnConstructorArguments)
    {
        M90::UnitTests::TestAssert assertMock;
        M90::UnitTests::TestLog logMock;
        M90::String::StringUtilities stringUtilities{ assertMock };

        M30::QueueProcessor processor(assertMock, logMock, stringUtilities);
        EXPECT_EQ(&processor.GetAssert(), &assertMock);
        EXPECT_EQ(&processor.GetLog(), &logMock);
        EXPECT_EQ(&processor.GetStringUtilities(), &stringUtilities);
    }
}
