// @file Ws28xxDeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M60_DeviceDrivers/Ws28xx/Ws28xxDeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/IDeviceDriver.hpp"
#include "../../../../main/M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include <vector>

namespace M60::Ws28xxTests
{
    class TestRmt : public M60::Ws28xx::IWs2812Rmt
    {
    public:
        bool Initialize() override
        {
            ++initializeCalls;
            return initializeResult;
        }
        bool Transmit(const uint8_t* data) override
        {
            ++transmitCalls;
            lastData = data;
            if (data != nullptr && copyLength > 0)
            {
                sentData.assign(data, data + copyLength);
            }
            return transmitResult;
        }
        bool WaitUntilDone() override
        {
            ++waitCalls;
            return waitResult;
        }

        bool initializeResult = true;
        bool transmitResult = true;
        bool waitResult = true;
        int initializeCalls = 0;
        int transmitCalls = 0;
        int waitCalls = 0;
        const uint8_t* lastData = nullptr;
        size_t copyLength = 0;
        std::vector<uint8_t> sentData;
    };

    class TestWs28xxModel : public M50::Ws28xx::IWs28xxDeviceModel
    {
    public:
        [[nodiscard]] uint16_t GetNumberOfLeds() const override { return 2; }
        void SetBrightness(uint8_t) override {}
        void SetPixel(uint16_t, uint8_t, uint8_t, uint8_t) override {}

        bool FillGrbBufferToSend(std::vector<RgbStruct>& rgbBuffer) override
        {
            ++fillCalls;
            lastBufferSize = rgbBuffer.size();
            if (!frameReady)
            {
                return false;
            }
            if (rgbBuffer.size() >= 2)
            {
                rgbBuffer[0] = { 0x11, 0x22, 0x33 };
                rgbBuffer[1] = { 0x44, 0x55, 0x66 };
            }
            return true;
        }

        void SetFrameReady() override {}
        RgbStruct* GetLeds() override { return nullptr; }

        size_t lastBufferSize = 0;
        int fillCalls = 0;
        bool frameReady = true;
    };

    TEST(Ws28xxDeviceDriverTest, InitializesAndSendsThroughDriverInterfaces)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M50::Ws28xx::Ws28xxDeviceModel model{ 2, 60, assertion, log, stringUtilities };
        model.Initialize();
        model.SetFrameReady();
        TestRmt rmt;
        M60::Ws28xx::Ws28xxDeviceDriver implementation{
            model, model, 2, rmt, assertion, stringUtilities };
        M60::Ws28xx::IWs28xxDeviceDriver& strip = implementation;
        M60::IDeviceDriver& deviceDriver = implementation;

        deviceDriver.Initialize();
        EXPECT_TRUE(strip.WriteToLedStrip());
        EXPECT_EQ(rmt.waitCalls, 0);
        strip.WaitForLedStrip();

        EXPECT_TRUE(deviceDriver.IsInitialized());
        EXPECT_EQ(rmt.initializeCalls, 1);
        EXPECT_EQ(rmt.transmitCalls, 1);
        EXPECT_EQ(rmt.waitCalls, 1);
        EXPECT_NE(rmt.lastData, nullptr);
    }

    TEST(Ws28xxDeviceDriverTest, PassesPreparedGrbBufferToRmt)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M50::Ws28xx::Ws28xxDeviceModel deviceModel{ 2, 60, assertion, log, stringUtilities };
        deviceModel.Initialize();
        TestWs28xxModel ws28xxModel;
        TestRmt rmt;
        rmt.copyLength = 6;
        M60::Ws28xx::Ws28xxDeviceDriver implementation{
            deviceModel, ws28xxModel, 2, rmt, assertion, stringUtilities };
        M60::Ws28xx::IWs28xxDeviceDriver& strip = implementation;

        implementation.Initialize();
        EXPECT_TRUE(strip.WriteToLedStrip());

        EXPECT_EQ(ws28xxModel.lastBufferSize, 2U);
        EXPECT_EQ(rmt.transmitCalls, 1);
        EXPECT_EQ(rmt.sentData, (std::vector<uint8_t>{
            0x11, 0x22, 0x33, 0x44, 0x55, 0x66 }));
    }

    TEST(Ws28xxDeviceDriverTest, SkipsTransmitWhenNoFrameIsReady)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M50::Ws28xx::Ws28xxDeviceModel model{ 2, 60, assertion, log, stringUtilities };
        model.Initialize();
        TestRmt rmt;
        M60::Ws28xx::Ws28xxDeviceDriver implementation{
            model, model, 2, rmt, assertion, stringUtilities };
        M60::Ws28xx::IWs28xxDeviceDriver& strip = implementation;

        implementation.Initialize();
        EXPECT_FALSE(strip.WriteToLedStrip());

        EXPECT_EQ(rmt.transmitCalls, 0);

        model.SetFrameReady();
        EXPECT_TRUE(strip.WriteToLedStrip());
        EXPECT_EQ(rmt.transmitCalls, 1);

        EXPECT_FALSE(strip.WriteToLedStrip());
        EXPECT_EQ(rmt.transmitCalls, 1);
    }

    TEST(Ws28xxDeviceDriverTest, KeepsPendingFrameUntilTransmitSucceeds)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M50::Ws28xx::Ws28xxDeviceModel deviceModel{
            2, 60, assertion, log, stringUtilities };
        deviceModel.Initialize();
        TestWs28xxModel ws28xxModel;
        TestRmt rmt;
        rmt.transmitResult = false;
        rmt.copyLength = 6;
        M60::Ws28xx::Ws28xxDeviceDriver implementation{
            deviceModel, ws28xxModel, 2, rmt, assertion, stringUtilities };
        M60::Ws28xx::IWs28xxDeviceDriver& strip = implementation;

        implementation.Initialize();
        EXPECT_FALSE(strip.WriteToLedStrip());
        EXPECT_EQ(ws28xxModel.fillCalls, 1);
        EXPECT_EQ(rmt.transmitCalls, 1);

        rmt.transmitResult = true;
        EXPECT_TRUE(strip.WriteToLedStrip());
        EXPECT_EQ(ws28xxModel.fillCalls, 1);
        EXPECT_EQ(rmt.transmitCalls, 2);
        EXPECT_EQ(rmt.sentData, (std::vector<uint8_t>{
            0x11, 0x22, 0x33, 0x44, 0x55, 0x66 }));
    }
}
