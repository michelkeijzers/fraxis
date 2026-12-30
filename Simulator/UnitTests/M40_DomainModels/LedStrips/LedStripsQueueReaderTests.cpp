// @file LedStripsQueueReaderTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M40_DomainModels/LedStrips/LedStripsQueueReader.hpp"
#include "../../../../main/M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "../../../../main/M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../../main/M90_Utilities/Algorithm/Algorithm.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M40TestDoubles.hpp"

namespace M40::LedStripsQueueTests
{
    using ELedPanelId = M30::Types::ELedPanelId;
    using Message = M30::LedStrips::LedStripsQueue::Message;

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
            queue{ rtosQueue },
            domainModel{
                { &stripsDeviceModel, &matrixPlayer1DeviceModel,
                    &matrixPlayer2DeviceModel },
                deviceModel, assertion, log, algorithm },
            reader{ queue, domainModel, assertion, log, strings }
        {
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M90::Algorithm::Algorithm algorithm;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::UnitTests::TestWs28xxDeviceModel stripsDeviceModel;
        M40::UnitTests::TestWs28xxDeviceModel matrixPlayer1DeviceModel;
        M40::UnitTests::TestWs28xxDeviceModel matrixPlayer2DeviceModel;
        TestRtosQueue rtosQueue;
        M30::LedStrips::LedStripsQueue queue;
        M40::LedStrips::LedStripsDomainModel domainModel;
        M40::LedStrips::LedStripsQueueReader reader;
    };

    static void HandleUnknownMessageType(Fixture& fixture)
    {
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = static_cast<Message::EType>(99);
        fixture.rtosQueue.hasMessage = true;
        fixture.reader.HandleMessage();
    }

    static void HandleUnknownPanelForPixel(Fixture& fixture)
    {
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::Pixel;
        fixture.rtosQueue.message.pixel.panelId = static_cast<ELedPanelId>(99);
        fixture.rtosQueue.hasMessage = true;
        fixture.reader.HandleMessage();
    }

    static void HandleUnknownPanelForFrameReady(Fixture& fixture)
    {
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::FrameReady;
        fixture.rtosQueue.message.frameReady.panelId = static_cast<ELedPanelId>(99);
        fixture.rtosQueue.hasMessage = true;
        fixture.reader.HandleMessage();
    }

    TEST(LedStripsQueueReaderTest, ReturnsFalseWhenQueueIsEmpty)
    {
        Fixture fixture;

        EXPECT_FALSE(fixture.reader.HandleMessage());
    }

    TEST(LedStripsQueueReaderTest, HandlesBrightnessMessage)
    {
        Fixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::Brightness;
        fixture.rtosQueue.message.brightness.percentage = 75;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.stripsDeviceModel.brightness, 75);
        EXPECT_EQ(fixture.matrixPlayer1DeviceModel.brightness, 75);
        EXPECT_EQ(fixture.matrixPlayer2DeviceModel.brightness, 75);
        EXPECT_FALSE(fixture.reader.HandleMessage());
    }

    TEST(LedStripsQueueReaderTest, HandlesStripPixelMessage)
    {
        Fixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::Pixel;
        fixture.rtosQueue.message.pixel.panelId = ELedPanelId::Strips5x72;
        fixture.rtosQueue.message.pixel.xPosition = 71;
        fixture.rtosQueue.message.pixel.yPosition = 0;
        fixture.rtosQueue.message.pixel.red = 10;
        fixture.rtosQueue.message.pixel.green = 20;
        fixture.rtosQueue.message.pixel.blue = 30;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader.HandleMessage());
        ASSERT_EQ(fixture.stripsDeviceModel.pixels.size(), 1U);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[0].index, 71);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[0].red, 10);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[0].green, 20);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[0].blue, 30);
        EXPECT_TRUE(fixture.assertion.lastBetweenPassed);
    }

    TEST(LedStripsQueueReaderTest, HandlesReversedSecondStripPixelMessage)
    {
        Fixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::Pixel;
        fixture.rtosQueue.message.pixel.panelId = ELedPanelId::Strips5x72;
        fixture.rtosQueue.message.pixel.xPosition = 0;
        fixture.rtosQueue.message.pixel.yPosition = 1;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader.HandleMessage());
        ASSERT_EQ(fixture.stripsDeviceModel.pixels.size(), 1U);
        EXPECT_EQ(fixture.stripsDeviceModel.pixels[0].index, 143);
    }

    TEST(LedStripsQueueReaderTest, HandlesMatrixPixelMessage)
    {
        Fixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::Pixel;
        fixture.rtosQueue.message.pixel.panelId = ELedPanelId::MatrixPlayer2;
        fixture.rtosQueue.message.pixel.xPosition = 15;
        fixture.rtosQueue.message.pixel.yPosition = 1;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader.HandleMessage());
        ASSERT_EQ(fixture.matrixPlayer2DeviceModel.pixels.size(), 1U);
        EXPECT_EQ(fixture.matrixPlayer2DeviceModel.pixels[0].index, 16);
        EXPECT_TRUE(fixture.stripsDeviceModel.pixels.empty());
        EXPECT_TRUE(fixture.matrixPlayer1DeviceModel.pixels.empty());
        EXPECT_TRUE(fixture.assertion.lastBetweenPassed);
    }

    TEST(LedStripsQueueReaderTest, HandlesFrameReadyMessage)
    {
        Fixture fixture;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type = Message::EType::FrameReady;
        fixture.rtosQueue.message.frameReady.panelId = ELedPanelId::MatrixPlayer1;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_FALSE(fixture.stripsDeviceModel.frameReady);
        EXPECT_TRUE(fixture.matrixPlayer1DeviceModel.frameReady);
        EXPECT_FALSE(fixture.matrixPlayer2DeviceModel.frameReady);
    }

    TEST(LedStripsQueueReaderTest, FailsOnUnknownMessageType)
    {
        Fixture fixture;

        EXPECT_DEATH(HandleUnknownMessageType(fixture), ".*");
    }

    TEST(LedStripsQueueReaderTest, FailsOnUnknownPanelForPixel)
    {
        Fixture fixture;

        EXPECT_DEATH(HandleUnknownPanelForPixel(fixture), ".*");
    }

    TEST(LedStripsQueueReaderTest, FailsOnUnknownPanelForFrameReady)
    {
        Fixture fixture;

        EXPECT_DEATH(HandleUnknownPanelForFrameReady(fixture), ".*");
    }
}
