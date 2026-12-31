// @file SpiTaskDeviceDriversDelegateTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "../../../../main/M60_DeviceDrivers/Spi/SpiTaskDeviceDriversDelegate.hpp"
#include "../../../../main/M60_DeviceDrivers/ITaskDeviceDriversDelegate.hpp"
#include "../../../../main/M40_DomainModels/Spi/SpiInputQueueWriter.hpp"
#include "../../../../main/M40_DomainModels/Spi/SpiOutputQueueReader.hpp"
#include "../../../../main/M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../../../main/M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../../../main/M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include "../../M40_DomainModels/M40TestDoubles.hpp"

namespace M60::SpiTests
{
    using SpiInputMessage = M30::Spi::SpiInputQueue::Message;
    using SpiOutputMessage = M30::Spi::SpiOutputQueue::Message;

    class TestInputRtosQueue : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void* itemToQueue, uint32_t) override
        {
            ++sendCalls;
            if (!sendResult)
            {
                return false;
            }
            sent.push_back(*static_cast<const SpiInputMessage*>(itemToQueue));
            return true;
        }

        bool Receive(void*, uint32_t) override { return false; }
        bool Peek(void*, uint32_t) override { return false; }

        [[nodiscard]] uint32_t MessagesWaiting() const override { return 0; }
        [[nodiscard]] uint32_t SpacesAvailable() const override { return 0; }

        int sendCalls = 0;
        bool sendResult = true;
        std::vector<SpiInputMessage> sent;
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

    class Fixture
    {
    public:
        Fixture()
        :
            strings{ assertion },
            deviceModel{ assertion, log, strings },
            domainModel{ deviceModel, sdDeviceModel, assertion, log },
            inputQueue{ inputRtosQueue },
            outputQueue{ outputRtosQueue },
            writer{ inputQueue, assertion, log, strings },
            reader{ outputQueue, domainModel, assertion, log, strings },
            delegate{ reader, writer, assertion, log }
        {
        }

        SpiOutputMessage MakeReadRequest()
        {
            SpiOutputMessage message{};
            message.type = SpiOutputMessage::EType::Read;
            message.requestId = 11;
            message.length = 10;
            const char path[] = "/apps/app_01.bin";
            for (size_t index = 0; index < sizeof(path) - 1U; index++)
            {
                message.fileName[index] = path[index];
            }
            return message;
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        M40::UnitTests::TestDeviceModel deviceModel;
        M40::UnitTests::TestMicroSdCardDeviceModel sdDeviceModel;
        M40::SpiService::MicroSdCardDomainModel domainModel;
        TestInputRtosQueue inputRtosQueue;
        TestOutputRtosQueue outputRtosQueue;
        M30::Spi::SpiInputQueue inputQueue;
        M30::Spi::SpiOutputQueue outputQueue;
        M40::SpiService::SpiInputQueueWriter writer;
        M40::SpiService::SpiOutputQueueReader reader;
        M60::SpiService::SpiTaskDeviceDriversDelegate delegate;
    };

    TEST(SpiTaskDeviceDriversDelegateTest, ExposesInjectedDependenciesAndRuns)
    {
        Fixture fixture;
        M60::ITaskDeviceDriversDelegate& delegate = fixture.delegate;

        EXPECT_EQ(&delegate.GetAssert(), &fixture.assertion);
        EXPECT_EQ(&delegate.GetLog(), &fixture.log);
        fixture.delegate.Initialize();
        fixture.delegate.Run();
        EXPECT_EQ(fixture.inputRtosQueue.sendCalls, 0);
    }

    TEST(SpiTaskDeviceDriversDelegateTest, SendsReaderResponsesToInputQueue)
    {
        Fixture fixture;
        fixture.sdDeviceModel.openFileResult = true;
        fixture.sdDeviceModel.seekFileResult = true;
        fixture.sdDeviceModel.readFileResult = true;
        fixture.sdDeviceModel.bytesReadValue = 2;
        fixture.outputRtosQueue.pending.push_back(fixture.MakeReadRequest());

        ASSERT_TRUE(fixture.reader.HandleMessage());
        ASSERT_TRUE(fixture.reader.HasPendingResponse());

        fixture.delegate.Run();

        ASSERT_EQ(fixture.inputRtosQueue.sent.size(), 2U);
        EXPECT_EQ(fixture.inputRtosQueue.sent[0].type,
            SpiInputMessage::EType::FileStatus);
        EXPECT_EQ(fixture.inputRtosQueue.sent[0].status,
            M30::Spi::EFileStatus::Ok);
        EXPECT_EQ(fixture.inputRtosQueue.sent[0].requestId, 11);
        EXPECT_EQ(fixture.inputRtosQueue.sent[1].type,
            SpiInputMessage::EType::FileDataChunk);
        EXPECT_EQ(fixture.inputRtosQueue.sent[1].bytesUsed, 2);
        EXPECT_EQ(fixture.inputRtosQueue.sent[1].requestId, 11);
        EXPECT_FALSE(fixture.reader.HasPendingResponse());

        fixture.delegate.Run();
        EXPECT_EQ(fixture.inputRtosQueue.sendCalls, 2);
    }

    TEST(SpiTaskDeviceDriversDelegateTest, StopsWhenSendFails)
    {
        Fixture fixture;
        fixture.sdDeviceModel.mounted = false;
        fixture.outputRtosQueue.pending.push_back(fixture.MakeReadRequest());
        ASSERT_TRUE(fixture.reader.HandleMessage());
        fixture.inputRtosQueue.sendResult = false;

        fixture.delegate.Run();

        EXPECT_EQ(fixture.inputRtosQueue.sendCalls, 1);
        EXPECT_TRUE(fixture.reader.HasPendingResponse());
        EXPECT_EQ(fixture.log.lastText, "Failed to send SPI response");
    }
}
