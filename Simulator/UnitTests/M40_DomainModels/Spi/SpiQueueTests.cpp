// @file SpiQueueTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <array>
#include <string>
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
    using SpiInputMessage = M30::Spi::SpiInputQueue::Message;
    using SpiOutputMessage = M30::Spi::SpiOutputQueue::Message;

    class TestInputRtosQueue : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void* itemToQueue, uint32_t /*msToWait*/) override
        {
            sent.push_back(*static_cast<const SpiInputMessage*>(itemToQueue));
            return sendResult;
        }

        bool Receive(void*, uint32_t) override { return false; }
        bool Peek(void*, uint32_t) override { return false; }
        [[nodiscard]] uint32_t MessagesWaiting() const override { return 0; }
        [[nodiscard]] uint32_t SpacesAvailable() const override { return 0; }

        std::vector<SpiInputMessage> sent;
        bool sendResult = true;
    };

    class TestOutputRtosQueue : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void*, uint32_t) override { return false; }

        bool Receive(void* item, uint32_t) override
        {
            if (pending.empty())
            {
                return false;
            }
            *static_cast<SpiOutputMessage*>(item) = pending.front();
            pending.erase(pending.begin());
            return true;
        }

        bool Peek(void*, uint32_t) override { return false; }
        [[nodiscard]] uint32_t MessagesWaiting() const override
        {
            return static_cast<uint32_t>(pending.size());
        }
        [[nodiscard]] uint32_t SpacesAvailable() const override { return 0; }

        std::vector<SpiOutputMessage> pending;
    };

    SpiOutputMessage MakeRequest(
        SpiOutputMessage::EType type,
        const char* filePath,
        uint8_t requestId)
    {
        SpiOutputMessage message{};
        message.type = type;
        message.requestId = requestId;
        size_t index = 0;
        while ((filePath[index] != '\0') &&
            (index < message.fileName.size()))
        {
            message.fileName[index] = filePath[index];
            ++index;
        }
        return message;
    }

    class InputWriterFixture
    {
    public:
        InputWriterFixture()
        :
            strings{ assertion },
            inputQueue{ rtosQueue },
            writer{ inputQueue, assertion, log, strings }
        {
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        TestInputRtosQueue rtosQueue;
        M30::Spi::SpiInputQueue inputQueue;
        M40::SpiService::SpiInputQueueWriter writer;
    };

    TEST(SpiInputQueueWriterTest, SendsFileStatusMessage)
    {
        InputWriterFixture fixture;

        EXPECT_TRUE(fixture.writer.SendFileStatus(
            M30::Spi::EFileStatus::Ok, 3));

        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        EXPECT_EQ(fixture.rtosQueue.sent[0].type,
            SpiInputMessage::EType::FileStatus);
        EXPECT_EQ(fixture.rtosQueue.sent[0].status,
            M30::Spi::EFileStatus::Ok);
        EXPECT_EQ(fixture.rtosQueue.sent[0].requestId, 3);
        EXPECT_EQ(fixture.log.textCalls, 0);
    }

    TEST(SpiInputQueueWriterTest, SendsDataChunkAndClampsLength)
    {
        InputWriterFixture fixture;
        const std::array<uint8_t, 3> data{ 1, 2, 3 };

        EXPECT_TRUE(fixture.writer.SendFileDataChunk(
            data.data(), 3, true, 5));
        ASSERT_EQ(fixture.rtosQueue.sent.size(), 1U);
        const auto& message = fixture.rtosQueue.sent[0];
        EXPECT_EQ(message.type, SpiInputMessage::EType::FileDataChunk);
        EXPECT_EQ(message.requestId, 5);
        EXPECT_EQ(message.bytesUsed, 3);
        EXPECT_TRUE(message.lastChunk);
        EXPECT_EQ(message.data[0], 1);
        EXPECT_EQ(message.data[2], 3);

        std::array<uint8_t, 600> largeData{};
        largeData[0] = 7;
        largeData[511] = 9;
        largeData[599] = 11;

        EXPECT_TRUE(fixture.writer.SendFileDataChunk(
            largeData.data(), 600, false, 6));
        ASSERT_EQ(fixture.rtosQueue.sent.size(), 2U);
        EXPECT_EQ(fixture.rtosQueue.sent[1].bytesUsed, 512);
        EXPECT_EQ(fixture.rtosQueue.sent[1].data[0], 7);
        EXPECT_EQ(fixture.rtosQueue.sent[1].data[511], 9);
        EXPECT_FALSE(fixture.rtosQueue.sent[1].lastChunk);
    }

    TEST(SpiInputQueueWriterTest, LogsErrorWhenSendFails)
    {
        InputWriterFixture fixture;
        fixture.rtosQueue.sendResult = false;

        EXPECT_FALSE(fixture.writer.SendFileStatus(
            M30::Spi::EFileStatus::NoCard, 1));

        EXPECT_EQ(fixture.log.textCalls, 1);
        EXPECT_EQ(fixture.log.lastTaskId, M30::Types::ETaskId::SpiTask);
        EXPECT_EQ(fixture.log.lastText, "Failed to send SPI response");
        EXPECT_EQ(fixture.log.lastLogLevel, M30::Types::ELogLevel::Error);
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
        fixture.rtosQueue.pending.push_back(MakeRequest(
            static_cast<SpiOutputMessage::EType>(99), "/apps/app_01.bin", 1));
        fixture.reader.HandleMessage();
    }

    TEST(SpiOutputQueueReaderTest, ReturnsFalseWhenQueueIsEmpty)
    {
        OutputReaderFixture fixture;

        EXPECT_FALSE(fixture.reader.HandleMessage());
        EXPECT_FALSE(fixture.reader.HasPendingResponse());
    }

    TEST(SpiOutputQueueReaderTest, RespondsWithNoCardWhenCardIsNotMounted)
    {
        OutputReaderFixture fixture;
        fixture.sdDeviceModel.mounted = false;
        fixture.rtosQueue.pending.push_back(MakeRequest(
            SpiOutputMessage::EType::Read, "/apps/app_01.bin", 7));

        EXPECT_TRUE(fixture.reader.HandleMessage());
        ASSERT_TRUE(fixture.reader.HasPendingResponse());
        const auto message = fixture.reader.PopPendingResponse();
        EXPECT_EQ(message.type, SpiInputMessage::EType::FileStatus);
        EXPECT_EQ(message.status, M30::Spi::EFileStatus::NoCard);
        EXPECT_EQ(message.requestId, 7);
        EXPECT_FALSE(fixture.reader.HasPendingResponse());
        EXPECT_TRUE(fixture.sdDeviceModel.lastPath.empty());
    }

    TEST(SpiOutputQueueReaderTest, ReadsFileAndReturnsChunk)
    {
        OutputReaderFixture fixture;
        fixture.sdDeviceModel.openFileResult = true;
        fixture.sdDeviceModel.seekFileResult = true;
        fixture.sdDeviceModel.readFileResult = true;
        fixture.sdDeviceModel.bytesReadValue = 3;
        auto request = MakeRequest(
            SpiOutputMessage::EType::Read, "/apps/app_01.bin", 9);
        request.offset = 12;
        request.length = 512;
        fixture.rtosQueue.pending.push_back(request);

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.sdDeviceModel.lastPath, "/apps/app_01.bin");
        EXPECT_EQ(fixture.sdDeviceModel.lastSeekOffset, 12U);
        EXPECT_EQ(fixture.sdDeviceModel.lastSeekOrigin, 0);
        EXPECT_EQ(fixture.sdDeviceModel.lastReadLength, 512U);
        EXPECT_TRUE(fixture.domainModel.GetDirty().IsDirty() == false);
        EXPECT_EQ(fixture.log.textCalls, 0);

        const auto status = fixture.reader.PopPendingResponse();
        EXPECT_EQ(status.type, SpiInputMessage::EType::FileStatus);
        EXPECT_EQ(status.status, M30::Spi::EFileStatus::Ok);
        EXPECT_EQ(status.requestId, 9);

        const auto chunk = fixture.reader.PopPendingResponse();
        EXPECT_EQ(chunk.type, SpiInputMessage::EType::FileDataChunk);
        EXPECT_EQ(chunk.requestId, 9);
        EXPECT_EQ(chunk.bytesUsed, 3);
        EXPECT_TRUE(chunk.lastChunk);
        EXPECT_FALSE(fixture.reader.HasPendingResponse());
    }

    TEST(SpiOutputQueueReaderTest, ReadWithZeroLengthReturnsStatusOnly)
    {
        OutputReaderFixture fixture;
        fixture.sdDeviceModel.openFileResult = true;
        auto request = MakeRequest(
            SpiOutputMessage::EType::Read, "/apps/app_01.bin", 2);
        request.length = 0;
        fixture.rtosQueue.pending.push_back(request);

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_TRUE(fixture.reader.HasPendingResponse());
        const auto status = fixture.reader.PopPendingResponse();
        EXPECT_EQ(status.status, M30::Spi::EFileStatus::Ok);
        EXPECT_FALSE(fixture.reader.HasPendingResponse());
    }

    TEST(SpiOutputQueueReaderTest, ReadRejectsEmptyFileName)
    {
        OutputReaderFixture fixture;
        fixture.rtosQueue.pending.push_back(MakeRequest(
            SpiOutputMessage::EType::Read, "", 4));

        EXPECT_TRUE(fixture.reader.HandleMessage());
        const auto status = fixture.reader.PopPendingResponse();
        EXPECT_EQ(status.status, M30::Spi::EFileStatus::InvalidFileName);
    }

    TEST(SpiOutputQueueReaderTest, ReadFailsWhenFileCannotBeOpened)
    {
        OutputReaderFixture fixture;
        fixture.sdDeviceModel.openFileResult = false;
        fixture.rtosQueue.pending.push_back(MakeRequest(
            SpiOutputMessage::EType::Read, "/apps/app_01.bin", 4));

        EXPECT_TRUE(fixture.reader.HandleMessage());
        const auto status = fixture.reader.PopPendingResponse();
        EXPECT_EQ(status.status, M30::Spi::EFileStatus::FileNotFound);
        EXPECT_FALSE(fixture.reader.HasPendingResponse());
        EXPECT_EQ(fixture.log.textCalls, 1);
        EXPECT_EQ(fixture.log.lastTaskId, M30::Types::ETaskId::SpiTask);
        EXPECT_EQ(fixture.log.lastText, "Failed to read from microSD card");
        EXPECT_EQ(fixture.log.lastLogLevel, M30::Types::ELogLevel::Error);
    }

    TEST(SpiOutputQueueReaderTest, ReadFailsWhenSeekFails)
    {
        OutputReaderFixture fixture;
        fixture.sdDeviceModel.openFileResult = true;
        fixture.sdDeviceModel.seekFileResult = false;
        auto request = MakeRequest(
            SpiOutputMessage::EType::Read, "/apps/app_01.bin", 4);
        request.length = 10;
        fixture.rtosQueue.pending.push_back(request);

        EXPECT_TRUE(fixture.reader.HandleMessage());
        const auto status = fixture.reader.PopPendingResponse();
        EXPECT_EQ(status.status, M30::Spi::EFileStatus::ReadError);
        EXPECT_FALSE(fixture.reader.HasPendingResponse());
        EXPECT_EQ(fixture.log.lastText, "Failed to read from microSD card");
    }

    TEST(SpiOutputQueueReaderTest, WriteReplacesFileAndLogsNothing)
    {
        OutputReaderFixture fixture;
        fixture.sdDeviceModel.fileExistsResult = true;
        fixture.sdDeviceModel.deleteFileResult = true;
        fixture.sdDeviceModel.openFileResult = true;
        fixture.sdDeviceModel.seekFileResult = true;
        fixture.sdDeviceModel.writeFileResult = true;
        auto request = MakeRequest(
            SpiOutputMessage::EType::Write, "/apps/app_01.bin", 6);
        request.dataLength = 3;
        request.data[0] = 1;
        request.data[1] = 2;
        request.data[2] = 3;
        request.lastChunk = true;
        fixture.rtosQueue.pending.push_back(request);

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.sdDeviceModel.lastWritten,
            (std::vector<uint8_t>{ 1, 2, 3 }));
        EXPECT_TRUE(fixture.domainModel.GetDirty().IsDirty());
        const auto status = fixture.reader.PopPendingResponse();
        EXPECT_EQ(status.type, SpiInputMessage::EType::FileStatus);
        EXPECT_EQ(status.status, M30::Spi::EFileStatus::Ok);
        EXPECT_EQ(status.requestId, 6);
        EXPECT_EQ(fixture.log.textCalls, 0);
    }

    TEST(SpiOutputQueueReaderTest, WriteFailsWhenOpenOrWriteFails)
    {
        OutputReaderFixture fixture;
        fixture.sdDeviceModel.openFileResult = false;
        auto request = MakeRequest(
            SpiOutputMessage::EType::Write, "/apps/app_01.bin", 6);
        request.dataLength = 2;
        fixture.rtosQueue.pending.push_back(request);

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.reader.PopPendingResponse().status,
            M30::Spi::EFileStatus::CannotCreateFile);
        EXPECT_EQ(fixture.log.textCalls, 1);
        EXPECT_EQ(fixture.log.lastText, "Failed to write to microSD card");

        fixture.sdDeviceModel.openFileResult = true;
        fixture.sdDeviceModel.writeFileResult = false;
        auto secondRequest = MakeRequest(
            SpiOutputMessage::EType::Write, "/apps/app_01.bin", 7);
        secondRequest.dataLength = 2;
        fixture.rtosQueue.pending.push_back(secondRequest);

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.reader.PopPendingResponse().status,
            M30::Spi::EFileStatus::WriteError);
        EXPECT_FALSE(fixture.domainModel.GetDirty().IsDirty());
        EXPECT_EQ(fixture.log.textCalls, 2);
        EXPECT_EQ(fixture.log.lastText, "Failed to write to microSD card");
        EXPECT_EQ(fixture.log.lastLogLevel, M30::Types::ELogLevel::Error);
    }

    TEST(SpiOutputQueueReaderTest, ExistsReturnsOkOrFileNotFound)
    {
        OutputReaderFixture fixture;
        fixture.sdDeviceModel.fileExistsResult = true;
        fixture.rtosQueue.pending.push_back(MakeRequest(
            SpiOutputMessage::EType::Exists, "/apps/app_01.bin", 1));
        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.reader.PopPendingResponse().status,
            M30::Spi::EFileStatus::Ok);

        fixture.sdDeviceModel.fileExistsResult = false;
        fixture.rtosQueue.pending.push_back(MakeRequest(
            SpiOutputMessage::EType::Exists, "/apps/app_01.bin", 2));
        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.reader.PopPendingResponse().status,
            M30::Spi::EFileStatus::FileNotFound);
    }

    TEST(SpiOutputQueueReaderTest, DeleteReturnsStatusPerOutcome)
    {
        OutputReaderFixture fixture;
        fixture.sdDeviceModel.fileExistsResult = false;
        fixture.rtosQueue.pending.push_back(MakeRequest(
            SpiOutputMessage::EType::Delete, "/apps/app_01.bin", 1));
        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.reader.PopPendingResponse().status,
            M30::Spi::EFileStatus::FileNotFound);

        fixture.sdDeviceModel.fileExistsResult = true;
        fixture.sdDeviceModel.deleteFileResult = true;
        fixture.rtosQueue.pending.push_back(MakeRequest(
            SpiOutputMessage::EType::Delete, "/apps/app_01.bin", 2));
        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.reader.PopPendingResponse().status,
            M30::Spi::EFileStatus::Ok);

        fixture.sdDeviceModel.deleteFileResult = false;
        fixture.rtosQueue.pending.push_back(MakeRequest(
            SpiOutputMessage::EType::Delete, "/apps/app_01.bin", 3));
        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.reader.PopPendingResponse().status,
            M30::Spi::EFileStatus::AccessError);
        EXPECT_EQ(fixture.log.textCalls, 1);
        EXPECT_EQ(fixture.log.lastText, "Failed to delete from microSD card");
    }

    TEST(SpiOutputQueueReaderTest, WaitsForPendingResponsesBeforeNextRequest)
    {
        OutputReaderFixture fixture;
        fixture.sdDeviceModel.openFileResult = true;
        fixture.sdDeviceModel.seekFileResult = true;
        fixture.sdDeviceModel.readFileResult = true;
        fixture.sdDeviceModel.bytesReadValue = 1;
        auto request = MakeRequest(
            SpiOutputMessage::EType::Read, "/apps/app_01.bin", 1);
        request.length = 10;
        fixture.rtosQueue.pending.push_back(request);
        fixture.rtosQueue.pending.push_back(MakeRequest(
            SpiOutputMessage::EType::Exists, "/apps/app_01.bin", 2));

        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_FALSE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.rtosQueue.pending.size(), 1U);

        EXPECT_TRUE(fixture.reader.HasPendingResponse());
        fixture.reader.PopPendingResponse();
        fixture.reader.PopPendingResponse();
        EXPECT_TRUE(fixture.reader.HandleMessage());
        EXPECT_EQ(fixture.reader.PopPendingResponse().requestId, 2);
    }

    TEST(SpiOutputQueueReaderTest, FailsOnUnknownMessageType)
    {
        OutputReaderFixture fixture;

        EXPECT_DEATH(HandleUnknownMessageType(fixture), ".*");
    }
}
