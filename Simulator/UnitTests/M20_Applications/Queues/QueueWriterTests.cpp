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
        EXPECT_EQ(fixture.i2cOutputWriter.GetDroppedMessageCount(), 0U);
    }

    TEST(QueueWriterTest, I2cOutputQueueWriterCountsDroppedMessagesWhenQueueIsFull)
    {
        M20::UnitTests::SendFixture fixture;
        fixture.i2cOutputMessages.sendResult = false;

        fixture.i2cOutputWriter.SendLed(M30::Types::ELedId::Player1, true);
        fixture.i2cOutputWriter.SendLcd2004PredefinedCharacter(0, 1);
        fixture.i2cOutputWriter.SendLcd2004CustomCharacter(0, {});
        fixture.i2cOutputWriter.SendLcd2004Line(1, "Hello");

        EXPECT_TRUE(fixture.i2cOutputMessages.sent.empty());
        EXPECT_EQ(fixture.i2cOutputWriter.GetDroppedMessageCount(), 4U);
    }

    TEST(QueueWriterTest, LedStripsQueueWriterCountsDroppedMessagesWhenQueueIsFull)
    {
        M20::UnitTests::SendFixture fixture;
        fixture.ledStripsMessages.sendResult = false;

        fixture.ledStripsWriter.SendLedStripsBrightness(50);
        fixture.ledStripsWriter.SendPixel(
            M30::Types::ELedPanelId::Strips5x72, 0, 0, 1, 2, 3);
        fixture.ledStripsWriter.SendFrameReady(M30::Types::ELedPanelId::Strips5x72);

        EXPECT_TRUE(fixture.ledStripsMessages.sent.empty());
        EXPECT_EQ(fixture.ledStripsWriter.GetDroppedMessageCount(), 3U);
    }

    TEST(QueueWriterTest, SevenSegmentsQueueWriterCountsDroppedMessagesWhenQueueIsFull)
    {
        M20::UnitTests::SendFixture fixture;
        fixture.sevenSegmentsMessages.sendResult = false;

        fixture.sevenSegmentsWriter.SendTm1637Enable(
            M30::Types::ETm1637Id::Player1, true);
        fixture.sevenSegmentsWriter.SendTm1637Brightness(
            M30::Types::ETm1637Id::Player1, 5);
        fixture.sevenSegmentsWriter.SendTm1637Value(
            M30::Types::ETm1637Id::Player1, 1234);
        fixture.sevenSegmentsWriter.SendTm1637Time(
            M30::Types::ETm1637Id::Player1, 12, 34);

        EXPECT_TRUE(fixture.sevenSegmentsMessages.sent.empty());
        EXPECT_EQ(fixture.sevenSegmentsWriter.GetDroppedMessageCount(), 4U);
    }

    TEST(QueueWriterTest, PassiveBuzzerQueueWriterSendsDutyCycle)
    {
        M20::UnitTests::SendFixture fixture;

        fixture.passiveBuzzerWriter.SendDutyCycle(
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer, 30);

        ASSERT_EQ(fixture.passiveBuzzerMessages.sent.size(), 1U);
        const auto& message = fixture.passiveBuzzerMessages.sent[0];
        using Message = M30::PassiveBuzzer::PassiveBuzzerQueue::Message;
        EXPECT_TRUE(message.type == Message::EType::SetDutyCycle);
        EXPECT_TRUE(message.setDutyCycle.passiveBuzzerId ==
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer);
        EXPECT_EQ(message.setDutyCycle.dutyCyclePercentage, 30);
    }

    TEST(QueueReaderTest, SpiInputQueueReaderRegistersQueueAndConsumesMessages)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings{ assertion };
        M20::UnitTests::RecordingRtosQueue<
            M30::Spi::SpiInputQueue::Message> messages;
        M30::Spi::SpiInputQueue queue{ messages };
        M20::UnitTests::SendFixture fixture;
        M20::Queues::SpiInputQueueReader reader{
            assertion, log, strings, queue,
            fixture.highscoresRepository };

        EXPECT_EQ(&reader.GetQueue(), &queue);

        M30::Spi::SpiInputQueue::Message message{};
        message.type =
            M30::Spi::SpiInputQueue::Message::EType::FileStatus;
        message.requestId = 1;
        message.status = M30::Spi::EFileStatus::Ok;
        messages.PushReceived(message);

        // A response without pending loader data is consumed.
        reader.HandleMessage();
        EXPECT_EQ(messages.receiveCalls, 1);
    }

}
