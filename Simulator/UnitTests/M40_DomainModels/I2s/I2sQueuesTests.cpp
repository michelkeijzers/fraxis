// @file I2sQueuesTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <array>
#include "../../../../main/M40_DomainModels/I2s/I2sInputQueueWriter.hpp"
#include "../../../../main/M40_DomainModels/I2s/I2sOutputQueueReader.hpp"
#include "../../../../main/M40_DomainModels/I2s/I2sDac/I2sDac.hpp"
#include "../../../../main/M40_DomainModels/I2s/I2sMicrophone/I2sMicrophone.hpp"
#include "../../../../main/M40_DomainModels/I2s/I2sMixer/I2sMixer.hpp"
#include "../../../../main/M30_Messages/I2s/I2sInputQueue.hpp"
#include "../../../../main/M30_Messages/I2s/I2sOutputQueue.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M40TestDoubles.hpp"

namespace M40::I2sQueueTests
{
    using Message = I2sOutputQueue::Message;

    class TestInputRtosQueue : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void*, uint32_t) override
        {
            ++sendCalls;
            return true;
        }

        bool Receive(void*, uint32_t) override { return false; }
        bool Peek(void*, uint32_t) override { return false; }
        [[nodiscard]] uint32_t MessagesWaiting() const override { return 0; }
        [[nodiscard]] uint32_t SpacesAvailable() const override { return 0; }

        int sendCalls = 0;
    };

    class TestOutputRtosQueue : public M81::RtosQueue::IRtosQueue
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
            dac{ dacDeviceModel, deviceModel, assertion, log },
            microphone{ microphoneDeviceModel, deviceModel, assertion, log },
            inputQueue{ inputRtosQueue },
            outputQueue{ outputRtosQueue }
        {
            inputWriter = std::make_unique<M40::I2s::I2sInputQueueWriter>(
                inputQueue, dac, microphone, mixer, assertion, log, strings);
            outputReader = std::make_unique<M40::I2s::I2sOutputQueueReader>(
                outputQueue, dac, microphone, mixer, assertion, log, strings);
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::UnitTests::TestMax53987aDeviceModel dacDeviceModel;
        M40::UnitTests::TestInmp1441DeviceModel microphoneDeviceModel;
        M40::I2s::I2sDac dac;
        M40::I2s::I2sMicrophone microphone;
        M40::I2s::I2sMixer mixer;
        TestInputRtosQueue inputRtosQueue;
        TestOutputRtosQueue outputRtosQueue;
        I2sInputQueue inputQueue;
        I2sOutputQueue outputQueue;
        std::unique_ptr<M40::I2s::I2sInputQueueWriter> inputWriter;
        std::unique_ptr<M40::I2s::I2sOutputQueueReader> outputReader;
    };

    TEST(I2sInputQueueWriterTest, SendMessagesIsCurrentlyEmpty)
    {
        Fixture fixture;

        fixture.inputWriter->SendMessages();

        EXPECT_EQ(fixture.inputRtosQueue.sendCalls, 0);
    }

    TEST(I2sOutputQueueReaderTest, ReturnsFalseWhenQueueIsEmpty)
    {
        Fixture fixture;

        EXPECT_FALSE(fixture.outputReader->HandleMessage());
    }

    TEST(I2sOutputQueueReaderTest, HandlesPlaySamplesMessage)
    {
        Fixture fixture;
        const std::array<int16_t, 2> samples{ 10, 20 };
        fixture.outputRtosQueue.message = {};
        fixture.outputRtosQueue.message.type = Message::EType::PlaySamples;
        fixture.outputRtosQueue.message.playSamples.buffer = samples.data();
        fixture.outputRtosQueue.message.playSamples.length = samples.size();
        fixture.outputRtosQueue.message.playSamples.deviceId =
            M30::Types::EI2sDeviceId::Dac;
        fixture.outputRtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.outputReader->HandleMessage());
        EXPECT_FALSE(fixture.outputReader->HandleMessage());
    }

    TEST(I2sOutputQueueReaderTest, HandlesPlayWavFileMessage)
    {
        Fixture fixture;
        fixture.outputRtosQueue.message = {};
        fixture.outputRtosQueue.message.type = Message::EType::PlayWavFile;
        fixture.outputRtosQueue.message.playWavFile.filename = "sound.wav";
        fixture.outputRtosQueue.message.playWavFile.stream = true;
        fixture.outputRtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.outputReader->HandleMessage());
    }

    TEST(I2sOutputQueueReaderTest, IgnoresUnknownMessageType)
    {
        Fixture fixture;
        fixture.outputRtosQueue.message = {};
        fixture.outputRtosQueue.message.type = static_cast<Message::EType>(99);
        fixture.outputRtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.outputReader->HandleMessage());
        EXPECT_EQ(fixture.assertion.failCalls, 0);
    }
}
