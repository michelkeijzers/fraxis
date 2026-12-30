// @file SevenSegmentsDisplaysQueueReaderTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <array>
#include <memory>
#include "../../../../main/M40_DomainModels/SevenSegmentsDisplays/SevenSegmentsDisplaysQueueReader.hpp"
#include "../../../../main/M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModel.hpp"
#include "../../../../main/M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M40TestDoubles.hpp"

namespace M40::SevenSegmentsDisplaysQueueTests
{
    using ETm1637Id = M30::Types::ETm1637Id;
    using Message = M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message;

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
            queue{ rtosQueue }
        {
            for (uint8_t index = 0; index < 3; ++index)
            {
                tm1637DeviceModels[index].numberOfDigits = 4;
                tm1637DomainModels[index] =
                    std::make_unique<M40::SevenSegmentsDisplays::Tm1637DomainModel>(
                        tm1637DeviceModels[index], deviceModel, assertion, log);
            }
            reader = std::make_unique<
                M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader>(
                    queue, tm1637DomainModels, assertion, log, strings);
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestDeviceModel deviceModel;
        std::array<M40::UnitTests::TestTm1637DeviceModel, 3> tm1637DeviceModels;
        M40::SevenSegmentsDisplays::Tm1637DomainModelArray tm1637DomainModels;
        TestRtosQueue rtosQueue;
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue queue;
        std::unique_ptr<M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader> reader;
    };

    static void HandleUnknownMessageType(Fixture& fixture)
    {
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = static_cast<Message::EType>(99);
        fixture.rtosQueue.hasMessage = true;
        fixture.reader->HandleMessage();
    }

    TEST(SevenSegmentsDisplaysQueueReaderTest, ReturnsFalseWhenQueueIsEmpty)
    {
        Fixture fixture;

        EXPECT_FALSE(fixture.reader->HandleMessage());
    }

    TEST(SevenSegmentsDisplaysQueueReaderTest, HandlesEnableMessage)
    {
        Fixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::Tm1637Enable;
        fixture.rtosQueue.message.tm1637Enable.id = ETm1637Id::Player1;
        fixture.rtosQueue.message.tm1637Enable.on = true;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_FALSE(fixture.tm1637DeviceModels[0].enabled);
        EXPECT_TRUE(fixture.tm1637DeviceModels[1].enabled);
        EXPECT_FALSE(fixture.tm1637DeviceModels[2].enabled);
        EXPECT_FALSE(fixture.reader->HandleMessage());
    }

    TEST(SevenSegmentsDisplaysQueueReaderTest, HandlesBrightnessMessage)
    {
        Fixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::Tm1637Brightness;
        fixture.rtosQueue.message.tm1637Brightness.id = ETm1637Id::Player2;
        fixture.rtosQueue.message.tm1637Brightness.brightness = 5;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_EQ(fixture.tm1637DeviceModels[2].brightness, 5);
    }

    TEST(SevenSegmentsDisplaysQueueReaderTest, HandlesValueMessage)
    {
        Fixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::Tm1637Value;
        fixture.rtosQueue.message.tm1637Value.id = ETm1637Id::CentralPanel;
        fixture.rtosQueue.message.tm1637Value.value = 4321;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_EQ(fixture.tm1637DeviceModels[0].digits[0], 1);
        EXPECT_EQ(fixture.tm1637DeviceModels[0].digits[1], 2);
        EXPECT_EQ(fixture.tm1637DeviceModels[0].digits[2], 3);
        EXPECT_EQ(fixture.tm1637DeviceModels[0].digits[3], 4);
    }

    TEST(SevenSegmentsDisplaysQueueReaderTest, HandlesTimeMessageAndChecksDigitCount)
    {
        Fixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::Tm1637Time;
        fixture.rtosQueue.message.tm1637Time.id = ETm1637Id::CentralPanel;
        fixture.rtosQueue.message.tm1637Time.first = 12;
        fixture.rtosQueue.message.tm1637Time.second = 34;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_EQ(fixture.assertion.equalsCalls, 1);
        EXPECT_TRUE(fixture.assertion.lastEqualsPassed);
        EXPECT_EQ(fixture.tm1637DeviceModels[0].digits[0], 4);
        EXPECT_EQ(fixture.tm1637DeviceModels[0].digits[1], 3);
        EXPECT_EQ(fixture.tm1637DeviceModels[0].digits[2], 2);
        EXPECT_EQ(fixture.tm1637DeviceModels[0].digits[3], 1);
        EXPECT_TRUE(fixture.tm1637DeviceModels[0].auxiliarySegments[2]);
    }

    TEST(SevenSegmentsDisplaysQueueReaderTest, TimeMessageReportsNonFourDigitDisplay)
    {
        Fixture fixture;
        fixture.tm1637DeviceModels[0].numberOfDigits = 6;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::Tm1637Time;
        fixture.rtosQueue.message.tm1637Time.id = ETm1637Id::CentralPanel;
        fixture.rtosQueue.message.tm1637Time.first = 12;
        fixture.rtosQueue.message.tm1637Time.second = 34;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader->HandleMessage());
        EXPECT_EQ(fixture.assertion.equalsCalls, 1);
        EXPECT_FALSE(fixture.assertion.lastEqualsPassed);
    }

    TEST(SevenSegmentsDisplaysQueueReaderTest, FailsOnUnknownMessageType)
    {
        Fixture fixture;

        EXPECT_DEATH(HandleUnknownMessageType(fixture), ".*");
    }
}
