// @file SpiQueueTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <array>
#include <vector>
#include "../../../../main/M40_DomainModels/Spi/SpiInputQueueWriter.hpp"
#include "../../../../main/M40_DomainModels/Spi/SpiOutputQueueReader.hpp"
#include "../../../../main/M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../../../main/M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../../../main/M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M40TestDoubles.hpp"

namespace M40::SpiQueueTests
{
    class TestInputRtosQueue : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void* itemToQueue, uint32_t /*msToWait*/) override
        {
            sent.push_back(*static_cast<const M30::Spi::SpiInputQueue::Message*>(
                itemToQueue));
            return sendResult;
        }

        bool Receive(void*, uint32_t) override { return false; }
        bool Peek(void*, uint32_t) override { return false; }
        [[nodiscard]] uint32_t MessagesWaiting() const override { return 0; }
        [[nodiscard]] uint32_t SpacesAvailable() const override { return 0; }

        std::vector<M30::Spi::SpiInputQueue::Message> sent;
        bool sendResult = true;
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
            *static_cast<M30::Spi::SpiOutputQueue::Message*>(item) = message;
            hasMessage = false;
            return true;
        }

        bool Peek(void*, uint32_t) override { return false; }
        [[nodiscard]] uint32_t MessagesWaiting() const override
        {
            return hasMessage ? 1U : 0U;
        }
        [[nodiscard]] uint32_t SpacesAvailable() const override { return 0; }

        M30::Spi::SpiOutputQueue::Message message{};
        bool hasMessage = false;
    };

    class InputWriterFixture
    {
    public:
        InputWriterFixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings },
            domainModel{ deviceModel, sdDeviceModel, assertion, log },
            inputQueue{ rtosQueue },
            writer{ inputQueue, domainModel, assertion, log, strings }
        {
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::UnitTests::TestMicroSdCardDeviceModel sdDeviceModel;
        M40::SpiService::MicroSdCardDomainModel domainModel;
        TestInputRtosQueue rtosQueue;
        M30::Spi::SpiInputQueue inputQueue;
        M40::SpiService::SpiInputQueueWriter writer;
    };

    TEST(SpiInputQueueWriterTest, SendsNothingWhenNotDirty)
    {
        InputWriterFixture fixture;

        fixture.writer.SendWrite();

        EXPECT_TRUE(fixture.rtosQueue.sent.empty());
        EXPECT_EQ(fixture.log.textCalls, 0);
    }

    TEST(SpiInputQueueWriterTest, SendsReadMessageAndClearsDirtyOnSuccess)
    {
        InputWriterFixture fixture;
        fixture.domainModel.GetDirty().MarkDirty();

        fixture.writer.SendWrite();

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        EXPECT_EQ(fixture.rtosQueue.sent[0].type,
            M30::Spi::SpiInputQueue::Message::EType::MicroSdCardRead);
        EXPECT_FALSE(fixture.domainModel.GetDirty().IsDirty());
        EXPECT_EQ(fixture.log.textCalls, 1);
        EXPECT_EQ(fixture.log.lastTaskId, M30::Types::ETaskId::SpiTask);
        EXPECT_EQ(fixture.log.lastText, "SPI messages sent");

        fixture.writer.SendWrite();
        EXPECT_EQ(fixture.rtosQueue.sent.size(), 1U);
    }

    TEST(SpiInputQueueWriterTest, KeepsDirtyWhenSendFails)
    {
        InputWriterFixture fixture;
        fixture.rtosQueue.sendResult = false;
        fixture.domainModel.GetDirty().MarkDirty();

        fixture.writer.SendWrite();

        EXPECT_EQ(fixture.rtosQueue.sent.size(), 1U);
        EXPECT_TRUE(fixture.domainModel.GetDirty().IsDirty());
        EXPECT_EQ(fixture.log.textCalls, 0);
    }

    class OutputReaderFixture
    {
    public:
        OutputReaderFixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings },
            domainModel{ deviceModel, sdDeviceModel, assertion, log },
            outputQueue{ rtosQueue },
            reader{ outputQueue, domainModel, assertion, log, strings }
        {
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::UnitTests::TestMicroSdCardDeviceModel sdDeviceModel;
        M40::SpiService::MicroSdCardDomainModel domainModel;
        TestOutputRtosQueue rtosQueue;
        M30::Spi::SpiOutputQueue outputQueue;
        M40::SpiService::SpiOutputQueueReader reader;
    };

    static void HandleUnknownMessageType(OutputReaderFixture& fixture)
    {
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            static_cast<M30::Spi::SpiOutputQueue::Message::EType>(99);
        fixture.rtosQueue.hasMessage = true;
        fixture.reader.HandleMessage();
    }

    TEST(SpiOutputQueueReaderTest, ReturnsFalseWhenQueueIsEmpty)
    {
        OutputReaderFixture fixture;

        EXPECT_FALSE(fixture.reader.HandleMessage());
    }

    TEST(SpiOutputQueueReaderTest, WritesReceivedDataToMicroSdCard)
    {
        OutputReaderFixture fixture;
        fixture.sdDeviceModel.writeFileResult = true;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            M30::Spi::SpiOutputQueue::Message::EType::MicroSdCardWrite;
        fixture.rtosQueue.message.microSdCardWrite.data =
            { 1, 2, 3 };
        fixture.rtosQueue.message.microSdCardWrite.length = 3;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.sdDeviceModel.lastWritten,
            (std::vector<uint8_t>{ 1, 2, 3 }));
        EXPECT_TRUE(fixture.domainModel.GetDirty().IsDirty());
        EXPECT_EQ(fixture.log.textCalls, 0);
        EXPECT_FALSE(fixture.reader.HandleMessage());
    }

    TEST(SpiOutputQueueReaderTest, LogsErrorWhenWriteFails)
    {
        OutputReaderFixture fixture;
        fixture.sdDeviceModel.writeFileResult = false;
        fixture.rtosQueue.message = {};
        fixture.rtosQueue.message.type =
            M30::Spi::SpiOutputQueue::Message::EType::MicroSdCardWrite;
        fixture.rtosQueue.message.microSdCardWrite.data = { 4, 5 };
        fixture.rtosQueue.message.microSdCardWrite.length = 2;
        fixture.rtosQueue.hasMessage = true;

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_FALSE(fixture.domainModel.GetDirty().IsDirty());
        EXPECT_EQ(fixture.log.textCalls, 1);
        EXPECT_EQ(fixture.log.lastTaskId, M30::Types::ETaskId::SpiTask);
        EXPECT_EQ(fixture.log.lastText, "Failed to write to microSD card");
        EXPECT_EQ(fixture.log.lastLogLevel, M30::Types::ELogLevel::Error);
    }

    TEST(SpiOutputQueueReaderTest, FailsOnUnknownMessageType)
    {
        OutputReaderFixture fixture;

        EXPECT_DEATH(HandleUnknownMessageType(fixture), ".*");
    }
}
