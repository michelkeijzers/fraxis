// @file QueueWriterTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M20_Applications/Queues/I2cOutputQueueWriter.hpp"
#include "../../../../main/M20_Applications/Queues/LedStripsQueueWriter.hpp"
#include "../../../../main/M20_Applications/Queues/PassiveBuzzerQueueWriter.hpp"
#include "../../../../main/M20_Applications/Queues/QueueWriters.hpp"
#include "../../../../main/M20_Applications/Queues/SevenSegmentsDisplaysQueueWriter.hpp"
#include "../../../../main/M20_Applications/Queues/SpiInputQueueReader.hpp"
#include "../../../../main/M20_Applications/Queues/SpiOutputQueueWriter.hpp"
#include "../../../../main/M30_Messages/Spi/SpiInputQueue.hpp"
#include "../TestSupport.hpp"
#include <string>
#include <utility>

namespace M20::QueuesTests
{
    TEST(QueueWritersTest, AccessorsReturnConstructorArguments)
    {
        M20::UnitTests::SendFixture fixture;

        auto& writers = fixture.queueWriters;

        EXPECT_EQ(&writers.GetI2cOutputQueueWriter(), &fixture.i2cOutputWriter);
        EXPECT_EQ(&writers.GetLedStripsQueueWriter(), &fixture.ledStripsWriter);
        EXPECT_EQ(&writers.GetPassiveBuzzerQueueWriter(),
            &fixture.passiveBuzzerWriter);
        EXPECT_EQ(&writers.GetSevenSegmentsDisplaysQueueWriter(),
            &fixture.sevenSegmentsWriter);
        EXPECT_EQ(&writers.GetSpiOutputQueueWriter(), &fixture.spiOutputWriter);
    }

    TEST(QueueWriterTest, WritersRegisterTheirQueue)
    {
        M20::UnitTests::SendFixture fixture;

        EXPECT_EQ(&fixture.i2cOutputWriter.GetQueue(),
            &fixture.i2cOutputQueue);
        EXPECT_EQ(&fixture.ledStripsWriter.GetQueue(),
            &fixture.ledStripsQueue);
        EXPECT_EQ(&fixture.passiveBuzzerWriter.GetQueue(),
            &fixture.passiveBuzzerQueue);
        EXPECT_EQ(&fixture.sevenSegmentsWriter.GetQueue(),
            &fixture.sevenSegmentsQueue);
        EXPECT_EQ(&fixture.spiOutputWriter.GetQueue(),
            &fixture.spiOutputQueue);
    }

    TEST(QueueWriterTest, I2cOutputQueueWriterCopiesLineContent)
    {
        M20::UnitTests::SendFixture fixture;

        fixture.i2cOutputWriter.SendLcd2004Line(1, "Hello");

        ASSERT_EQ(fixture.i2cOutputMessages.sent.size(), 1U);
        const auto& message = fixture.i2cOutputMessages.sent[0];
        EXPECT_TRUE(message.type ==
            M30::I2c::I2cOutputQueue::Message::EType::Lcd2004Line);
        EXPECT_EQ(message.lcd2004Line.number, 1);
        EXPECT_EQ(std::string(message.lcd2004Line.content.data()), "Hello");
    }

    TEST(QueueReaderTest, SpiInputQueueReaderRegistersQueueAndConsumesMessages)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M20::UnitTests::RecordingRtosQueue<
            M30::Spi::SpiInputQueue::Message> messages;
        M30::Spi::SpiInputQueue queue{ messages };
        M20::Queues::SpiInputQueueReader reader{
            assertion, log, strings, queue };

        EXPECT_EQ(&reader.GetQueue(), &queue);

        M30::Spi::SpiInputQueue::Message message{};
        message.type =
            M30::Spi::SpiInputQueue::Message::EType::MicroSdCardRead;
        message.microSdCardRead.length = 4;
        messages.PushReceived(message);

        // Current implementation consumes the message and returns false.
        EXPECT_FALSE(reader.HandleMessage());
        EXPECT_EQ(messages.receiveCalls, 1);
        EXPECT_FALSE(reader.HandleMessage());
        EXPECT_EQ(messages.receiveCalls, 2);
    }

}
