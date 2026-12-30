// @file SpiTaskDeviceDriversDelegateTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M60_DeviceDrivers/Spi/SpiTaskDeviceDriversDelegate.hpp"
#include "../../../../main/M60_DeviceDrivers/ITaskDeviceDriversDelegate.hpp"
#include "../../../../main/M40_DomainModels/Spi/SpiInputQueueWriter.hpp"
#include "../../../../main/M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../../../main/M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../../../main/M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M60::SpiTests
{
    class TestRtosQueue : public M81::RtosQueue::IRtosQueue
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

    TEST(SpiTaskDeviceDriversDelegateTest, ExposesInjectedDependenciesAndRuns)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        TestRtosQueue rtosQueue;
        M30::Spi::SpiInputQueue spiInputQueue{ rtosQueue };
        M50::SpiService::MicroSdCardDeviceModel deviceModel{
            assertion, log, stringUtilities };
        M40::SpiService::MicroSdCardDomainModel microSdCard{
            deviceModel, deviceModel, assertion, log };
        M40::SpiService::SpiInputQueueWriter writer{
            spiInputQueue, microSdCard, assertion, log, stringUtilities };
        M60::SpiService::SpiTaskDeviceDriversDelegate implementation{
            writer, assertion, log };
        M60::ITaskDeviceDriversDelegate& delegate = implementation;

        EXPECT_EQ(&delegate.GetAssert(), &assertion);
        EXPECT_EQ(&delegate.GetLog(), &log);
        implementation.Initialize();
        implementation.Run();
        EXPECT_EQ(rtosQueue.sendCalls, 0);

        microSdCard.GetDirty().MarkDirty();
        implementation.Run();
        EXPECT_EQ(rtosQueue.sendCalls, 1);
        EXPECT_FALSE(microSdCard.GetDirty().IsDirty());
    }
}
