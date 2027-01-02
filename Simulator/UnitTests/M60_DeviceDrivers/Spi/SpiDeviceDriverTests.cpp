// @file SpiDeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M60_DeviceDrivers/Spi/SpiDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/Spi/ISpiDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/IDeviceDriver.hpp"
#include "../../../../main/M80_Services/SpiService/ISpiService.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M60::SpiTests
{
    class TestSpi : public M80::SpiService::ISpiService
    {
    public:
        bool IsValidPort(uint8_t port) override
        {
            ++isValidPortCalls;
            lastPort = port;
            return true;
        }

        bool ParamConfig(uint8_t port, uint8_t mosi, uint8_t miso, uint8_t sclk, uint8_t cs, uint32_t frequency) override
        {
            ++paramConfigCalls;
            configuredPort = port;
            mosiPin = mosi;
            misoPin = miso;
            sclkPin = sclk;
            csPin = cs;
            configuredFrequency = frequency;
            return paramConfigResult;
        }

        bool DriverInstall(uint8_t port) override
        {
            ++driverInstallCalls;
            installedPort = port;
            return driverInstallResult;
        }

        bool Transfer(uint8_t, const uint8_t*, uint8_t*, size_t, uint32_t) override { return true; }
        bool Write(uint8_t, const uint8_t*, size_t, uint32_t) override { return true; }
        bool Read(uint8_t, uint8_t*, size_t, uint32_t) override { return true; }
        void* TransactionCreate(uint8_t, size_t) override { return nullptr; }
        void TransactionDelete(void*) override {}
        bool TransactionAddCommand(void*, uint16_t, size_t) override { return true; }
        bool TransactionAddData(void*, const uint8_t*, size_t, bool) override { return true; }
        bool TransactionExecute(void*, uint32_t) override { return true; }

        size_t isValidPortCalls = 0;
        size_t paramConfigCalls = 0;
        size_t driverInstallCalls = 0;
        uint8_t lastPort = 0;
        uint8_t configuredPort = 0;
        uint8_t installedPort = 0;
        uint8_t mosiPin = 0;
        uint8_t misoPin = 0;
        uint8_t sclkPin = 0;
        uint8_t csPin = 0;
        uint32_t configuredFrequency = 0;
        bool paramConfigResult = true;
        bool driverInstallResult = true;
    };

    TEST(SpiDeviceDriverTest, InitializesTheInjectedServiceThroughItsInterfaces)
    {
        M90::UnitTests::TestAssert assertion;
        M90::String::StringUtilities stringUtilities{ assertion };
        TestSpi spi;
        M60::SpiService::SpiDeviceDriver implementation{
             1, 23, 19, 18, 10, 4'000'000, spi, assertion };
        EXPECT_TRUE(implementation.Initialize());

        EXPECT_EQ(&implementation.GetSpi(), &spi);
        EXPECT_TRUE(implementation.IsInitialized());
        EXPECT_EQ(spi.isValidPortCalls, 1U);
        EXPECT_EQ(spi.lastPort, 1U);

        EXPECT_EQ(spi.paramConfigCalls, 1U);
        EXPECT_EQ(spi.configuredPort, 1U);
        EXPECT_EQ(spi.mosiPin, 23U);
        EXPECT_EQ(spi.misoPin, 19U);
        EXPECT_EQ(spi.sclkPin, 18U);
        EXPECT_EQ(spi.csPin, 10U);
        EXPECT_EQ(spi.configuredFrequency, 4'000'000U);
        EXPECT_EQ(spi.driverInstallCalls, 1U);
        EXPECT_EQ(spi.installedPort, 1U);
    }

    TEST(SpiDeviceDriverTest, ReturnsFalseAndLogsWhenConfigurationFails)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        TestSpi spi;
        spi.paramConfigResult = false;
        M60::SpiService::SpiDeviceDriver implementation{
            1, 23, 19, 18, 10, 4'000'000, spi, assertion, &log };

        EXPECT_FALSE(implementation.Initialize());
        EXPECT_FALSE(implementation.IsInitialized());
        EXPECT_EQ(spi.paramConfigCalls, 1U);
        EXPECT_EQ(spi.driverInstallCalls, 0U);
        EXPECT_EQ(log.lastText, "SPI initialization failed");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
    }
}
