// @file PassiveBuzzerQueueReaderTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M40_DomainModels/PassiveBuzzer/PassiveBuzzerQueueReader.hpp"
#include "../../../../main/M40_DomainModels/PassiveBuzzer/PassiveBuzzerDomainModel.hpp"
#include "../../../../main/M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M40TestDoubles.hpp"

namespace M40::PassiveBuzzerQueueTests
{
    using Message = M30::PassiveBuzzer::PassiveBuzzerQueue::Message;

    class TestRtosQueue : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void*, uint32_t) override { return false; }

        bool Receive(void* item, uint32_t) override
        {
            if (!hasMessage)
            {
                return false;
            }
            *static_cast<Message*>(item) = message;
            hasMessage = false;
            return true;
        }

        bool Peek(void*, uint32_t) override { return false; }
        [[nodiscard]] uint32_t MessagesWaiting() const override
        {
            return hasMessage ? 1U : 0U;
        }
        [[nodiscard]] uint32_t SpacesAvailable() const override { return 0; }

        Message message{};
        bool hasMessage = false;
    };

    class Fixture
    {
    public:
        Fixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings },
            domainModel{ buzzerDeviceModel, deviceModel, assertion, log },
            queue{ rtosQueue },
            reader{ queue, domainModel, assertion, log, strings }
        {
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::UnitTests::TestPassiveBuzzerDeviceModel buzzerDeviceModel;
        M40::PassiveBuzzer::PassiveBuzzerDomainModel domainModel;
        TestRtosQueue rtosQueue;
        M30::PassiveBuzzer::PassiveBuzzerQueue queue;
        M40::PassiveBuzzer::PassiveBuzzerQueueReader reader;
    };

    TEST(PassiveBuzzerQueueReaderTest, ReturnsFalseWhenQueueIsEmpty)
    {
        Fixture fixture;

        EXPECT_FALSE(fixture.reader.HandleMessage());
    }

    TEST(PassiveBuzzerQueueReaderTest, HandlesPlayMessage)
    {
        Fixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::Play;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_TRUE(fixture.domainModel.IsPlaying());
        EXPECT_FALSE(fixture.reader.HandleMessage());
    }

    TEST(PassiveBuzzerQueueReaderTest, HandlesStopMessage)
    {
        Fixture fixture;
        fixture.domainModel.Start();
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::Stop;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_FALSE(fixture.domainModel.IsPlaying());
    }

    TEST(PassiveBuzzerQueueReaderTest, HandlesSetFrequencyMessage)
    {
        Fixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::SetFrequency;
        fixture.rtosQueue.message.setFrequency.frequency = 880;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.domainModel.GetFrequency(), 880U);
    }

    TEST(PassiveBuzzerQueueReaderTest, HandlesSetDutyCycleMessage)
    {
        Fixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::SetDutyCycle;
        fixture.rtosQueue.message.setDutyCycle.dutyCyclePercentage = 25;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.domainModel.GetDutyCyclePercentage(), 25U);
    }

    TEST(PassiveBuzzerQueueReaderTest, IgnoresUnknownMessageType)
    {
        Fixture fixture;
        fixture.domainModel.SetFrequency(123);
        fixture.domainModel.Start();
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = static_cast<Message::EType>(99);
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.domainModel.GetFrequency(), 123U);
        EXPECT_TRUE(fixture.domainModel.IsPlaying());
        EXPECT_EQ(fixture.assertion.failCalls, 0);
    }
}
