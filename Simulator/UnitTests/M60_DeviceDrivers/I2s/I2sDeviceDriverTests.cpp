// @file I2sDeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M60_DeviceDrivers/I2s/I2sDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/I2s/II2sDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/I2s/I2sTaskDeviceDriversDelegate.hpp"
#include "../../../../main/M60_DeviceDrivers/I2s/Inmp1441/Inmp1441DeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/I2s/Max53987a/Max53987aDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/ITaskDeviceDriversDelegate.hpp"
#include "../../../../main/M50_DeviceModels/I2s/Inmp1441/IInmp1441DeviceModel.hpp"
#include "../../../../main/M50_DeviceModels/I2s/Max53987a/IMax53987aDeviceModel.hpp"
#include "../../../../main/M80_Services/I2s/II2sService.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include <array>

namespace M60::I2sTests
{
    class TestI2sService : public M80::I2s::II2sService
    {
    public:
        bool ParamConfig(uint8_t port, uint8_t bclk, uint8_t ws, uint8_t din, uint8_t dout,
            uint32_t rate, uint16_t bits, uint8_t channels) override
        {
            ++paramConfigCalls;
            configuration = { port, bclk, ws, din, dout, rate, bits, channels };
            return paramConfigResult;
        }
        bool DriverInstall(uint8_t port) override { ++installCalls; installedPort = port; return installResult; }
        bool Start(uint8_t port) override { ++startCalls; lastPort = port; return startResult; }
        bool Stop(uint8_t port) override { ++stopCalls; lastPort = port; return stopResult; }
        size_t Read(uint8_t port, void* buffer, size_t length, uint32_t timeout) override
        {
            ++readCalls; lastPort = port; lastTimeout = timeout; lastLength = length;
            if (buffer != nullptr && length > 0) { *static_cast<uint8_t*>(buffer) = readValue; }
            return readResult;
        }
        size_t Write(uint8_t port, const void* buffer, size_t length, uint32_t timeout) override
        {
            ++writeCalls; lastPort = port; lastTimeout = timeout; lastBuffer = buffer; lastLength = length;
            return writeResult;
        }
        bool SetClock(uint8_t, uint32_t) override { return true; }

        struct Configuration
        {
            uint8_t port, bclk, ws, din, dout;
            uint32_t rate;
            uint16_t bits;
            uint8_t channels;
        } configuration{};
        size_t paramConfigCalls = 0, installCalls = 0, startCalls = 0, stopCalls = 0;
        size_t readCalls = 0, writeCalls = 0, lastLength = 0;
        uint8_t installedPort = 0, lastPort = 0, readValue = 0x5A;
        uint32_t lastTimeout = 0;
        const void* lastBuffer = nullptr;
        size_t readResult = 1, writeResult = 2;
        bool paramConfigResult = true, installResult = true, startResult = true, stopResult = true;
    };

    TEST(I2sDeviceDriverTest, ForwardsConfigurationAndAudioOperationsThroughInterfaces)
    {
        M90::UnitTests::TestAssert assertion;
        M90::String::StringUtilities stringUtilities{ assertion };
        TestI2sService service;
        M60::I2s::I2sDeviceDriver implementation{ assertion, stringUtilities };
        M60::I2s::II2sDeviceDriver& driver = implementation;
        driver.SetI2s(service);
        driver.SetConfiguration(1, 2, 3, 4, 5, 48'000, 24, 2);
        EXPECT_EQ(&driver.GetI2s(), &service);
        EXPECT_FALSE(implementation.IsInitialized());

        implementation.Initialize();
        EXPECT_TRUE(implementation.IsInitialized());
        EXPECT_EQ(service.paramConfigCalls, 1U);
        EXPECT_EQ(service.configuration.port, 1U);
        EXPECT_EQ(service.configuration.bclk, 2U);
        EXPECT_EQ(service.configuration.ws, 3U);
        EXPECT_EQ(service.configuration.din, 4U);
        EXPECT_EQ(service.configuration.dout, 5U);
        EXPECT_EQ(service.configuration.rate, 48'000U);
        EXPECT_EQ(service.configuration.bits, 24U);
        EXPECT_EQ(service.configuration.channels, 2U);
        EXPECT_EQ(service.installCalls, 1U);

        std::array<uint8_t, 4> buffer{};
        EXPECT_EQ(driver.Read(buffer.data(), buffer.size(), 17), service.readResult);
        EXPECT_EQ(buffer[0], service.readValue);
        EXPECT_EQ(service.lastPort, 1U);
        EXPECT_EQ(service.lastTimeout, 17U);
        EXPECT_EQ(driver.Write(buffer.data(), buffer.size(), 21), service.writeResult);
        EXPECT_EQ(service.lastBuffer, buffer.data());
        EXPECT_EQ(service.lastLength, buffer.size());
        EXPECT_EQ(service.lastTimeout, 21U);
        EXPECT_TRUE(driver.Start());
        EXPECT_TRUE(driver.Stop());
        EXPECT_EQ(service.startCalls, 1U);
        EXPECT_EQ(service.stopCalls, 1U);
    }

    TEST(I2sTaskDeviceDriversDelegateTest, ExposesInjectedDependenciesAndRuns)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M60::I2s::I2sTaskDeviceDriversDelegate implementation{ assertion, log };
        M60::ITaskDeviceDriversDelegate& delegate = implementation;

        EXPECT_EQ(&delegate.GetAssert(), &assertion);
        EXPECT_EQ(&delegate.GetLog(), &log);
        implementation.Initialize();
        implementation.Run();
    }

    class TestInmp1441Model : public M50::I2s::IInmp1441DeviceModel
    {
    public:
        uint8_t GetI2sPort() const override { return port; }
        void SetI2sPort(uint8_t value) override { port = value; }
        bool IsRecording() const override { return recording; }
        void SetRecording(bool value) override { recording = value; }
        uint8_t port = 0;
        bool recording = false;
    };

    class TestMax53987aModel : public M50::I2s::IMax53987aDeviceModel
    {
    public:
        uint8_t GetI2sPort() const override { return port; }
        void SetI2sPort(uint8_t value) override { port = value; }
        uint8_t port = 0;
    };

    TEST(I2sDeviceDriverTest, MicrophoneRecordingGatesReadsAndConvertsBytesToSamples)
    {
        M90::UnitTests::TestAssert assertion;
        M90::String::StringUtilities stringUtilities{ assertion };
        TestI2sService service;
        M60::I2s::Inmp1441DeviceDriver implementation{ assertion, stringUtilities };
        M60::I2s::IInmp1441DeviceDriver& microphone = implementation;
        TestInmp1441Model model;
        microphone.SetInmp1441DeviceModel(model);
        implementation.SetI2s(service);
        implementation.SetConfiguration(0, 1, 2, 3, 4, 16'000, 16, 1);
        std::array<int16_t, 2> samples{};

        EXPECT_EQ(&microphone.GetInmp1441DeviceModel(), &model);
        EXPECT_EQ(microphone.ReadSamples(samples.data(), samples.size()), 0U);
        EXPECT_EQ(service.readCalls, 0U);
        microphone.StartRecording();
        service.readResult = 3;
        EXPECT_EQ(microphone.ReadSamples(samples.data(), samples.size()), 1U);
        EXPECT_EQ(service.lastLength, sizeof(samples));
        EXPECT_EQ(service.lastTimeout, 100U);
        microphone.StopRecording();
        EXPECT_EQ(microphone.ReadSamples(samples.data(), samples.size()), 0U);
        EXPECT_EQ(service.startCalls, 1U);
        EXPECT_EQ(service.stopCalls, 1U);
    }

    TEST(I2sDeviceDriverTest, DacWritesSamplesAsPcmBytes)
    {
        M90::UnitTests::TestAssert assertion;
        M90::String::StringUtilities stringUtilities{ assertion };
        TestI2sService service;
        M60::I2s::Max53987aDeviceDriver implementation{ assertion, stringUtilities };
        M60::I2s::IMax53987aDeviceDriver& dac = implementation;
        TestMax53987aModel model;
        dac.SetMax53987aDeviceModel(model);
        implementation.SetI2s(service);
        implementation.SetConfiguration(1, 2, 3, 4, 5, 48'000, 16, 2);
        implementation.Initialize();
        const std::array<int16_t, 2> samples{ -1, 1 };

        EXPECT_EQ(&dac.GetMax53987aDeviceModel(), &model);
        EXPECT_EQ(implementation.WriteSamples(samples.data(), samples.size()), 1U);
        EXPECT_EQ(service.lastLength, sizeof(samples));
        EXPECT_EQ(service.lastTimeout, 100U);
        EXPECT_EQ(service.lastBuffer, samples.data());
    }
}
