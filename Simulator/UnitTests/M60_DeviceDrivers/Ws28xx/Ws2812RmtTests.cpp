// @file Ws2812RmtTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M60_DeviceDrivers/Ws28xx/Ws2812Rmt.hpp"
#include "../../../../main/M80_Services/RmtService/IRmtService.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"

namespace M60::Ws28xxTests
{
    class MockRmt : public M80::RmtService::IRmtService
    {
    public:
      using BytesEncoderConfig = M80::RmtService::BytesEncoderConfig;

      esp_err_t DelEncoder(uint8_t channel) override
      {
          DelEncoderCallCount++;
          LastChannel = channel;
          return DelEncoderResult;
      }

        esp_err_t DelChannel(uint8_t channel) override
        {
            DelChannelCallCount++;
            LastChannel = channel;
            return DelChannelResult;
        }

        esp_err_t NewTxChannel(uint8_t channel, uint8_t gpio_num) override
        {
            NewTxChannelCallCount++;
            LastChannel = channel;
            LastPin = gpio_num;
            return NewTxChannelResult;
        }

        esp_err_t Enable(uint8_t channel) override
        {
            EnableCallCount++;
            LastChannel = channel;
            return EnableResult;
        }

        esp_err_t NewBytesEncoder(uint8_t channel,
                                  const BytesEncoderConfig &config) override
        {
            NewBytesEncoderCallCount++;
            LastChannel = channel;
            LastEncoderConfig = config;
            return NewBytesEncoderResult;
        }

        esp_err_t Transmit(uint8_t channel, const void *payload,
                           size_t buffer_size) override
        {
            TransmitCallCount++;
            TransmitChannel = channel;
            LastBufferSize = buffer_size;
            LastPayload = payload;
            return TransmitResult;
        }

        esp_err_t TxWaitAllDone(
            uint8_t channel,
            uint32_t timeoutInMs) override
        {
            TxWaitAllDoneCallCount++;
            LastChannel = channel;
            LastWaitTimeoutMs = timeoutInMs;
            return TxWaitAllDoneResult;
        }

    public:
        size_t NewTxChannelCallCount = 0;
        size_t EnableCallCount = 0;
        size_t NewBytesEncoderCallCount = 0;
        size_t DelEncoderCallCount = 0;
        size_t DelChannelCallCount = 0;
        size_t TransmitCallCount = 0;
        size_t TxWaitAllDoneCallCount = 0;

        uint8_t LastChannel = 0;
        uint8_t TransmitChannel = 0;
        uint8_t LastPin = 0;
        size_t LastBufferSize = 0;
        const void *LastPayload = nullptr;
        BytesEncoderConfig LastEncoderConfig{};
        uint32_t LastWaitTimeoutMs = 0;

        esp_err_t NewTxChannelResult = ESP_OK;
        esp_err_t EnableResult = ESP_OK;
        esp_err_t NewBytesEncoderResult = ESP_OK;
        esp_err_t DelEncoderResult = ESP_OK;
        esp_err_t DelChannelResult = ESP_OK;
        esp_err_t TransmitResult = ESP_OK;
        esp_err_t TxWaitAllDoneResult = ESP_OK;
    };

    class Ws2812RmtTest : public ::testing::Test
    {
    protected:
        M90::UnitTests::TestAssert assertion;
        MockRmt mockRmt;
    };

    TEST_F(Ws2812RmtTest, Initialize_ConfiguresAndEnablesRmtChannel)
    {
        {
            M60::Ws28xx::Ws2812Rmt ledStrip(assertion, 4, 2, 8, mockRmt);
            ledStrip.Initialize();

            EXPECT_EQ(mockRmt.NewTxChannelCallCount, 1U);
            EXPECT_EQ(mockRmt.LastChannel, 2U);
            EXPECT_EQ(mockRmt.LastPin, 4U);
            EXPECT_EQ(mockRmt.EnableCallCount, 1U);
            EXPECT_EQ(mockRmt.NewBytesEncoderCallCount, 1U);
            EXPECT_EQ(mockRmt.LastEncoderConfig.bit0HighTicks, 4U);
            EXPECT_EQ(mockRmt.LastEncoderConfig.bit0LowTicks, 9U);
            EXPECT_EQ(mockRmt.LastEncoderConfig.bit1HighTicks, 8U);
            EXPECT_EQ(mockRmt.LastEncoderConfig.bit1LowTicks, 5U);
        }

        EXPECT_EQ(mockRmt.DelEncoderCallCount, 1U);
        EXPECT_EQ(mockRmt.DelChannelCallCount, 1U);
        EXPECT_EQ(mockRmt.LastChannel, 2U);
    }

    TEST_F(Ws2812RmtTest, FailedInitializeDoesNotAssertOrDeleteMissingResources)
    {
        M90::UnitTests::TestLog log;
        mockRmt.NewTxChannelResult = ESP_FAIL;
        {
            M60::Ws28xx::Ws2812Rmt ledStrip(assertion, 4, 2, 8, mockRmt, &log);
            EXPECT_FALSE(ledStrip.Initialize());
        }

        EXPECT_EQ(mockRmt.DelEncoderCallCount, 0U);
        EXPECT_EQ(mockRmt.DelChannelCallCount, 0U);
        EXPECT_EQ(log.lastText, "Failed to create RMT channel");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
    }

    TEST_F(Ws2812RmtTest, Transmit_StartsEncodedSymbolsWithoutWaiting)
    {
        M60::Ws28xx::Ws2812Rmt ledStrip(assertion, 4, 2, 2, mockRmt);
        ledStrip.Initialize();

        // Sample GRB data for 2 LEDs (Green, Red, Blue)
        uint8_t grbData[6] = {
            0xFF, 0x00, 0x00, // LED 0: Green
            0x00, 0xFF, 0x00  // LED 1: Red
        };

        ledStrip.Transmit(grbData);

        EXPECT_EQ(mockRmt.TransmitCallCount, 1U);
        EXPECT_EQ(mockRmt.TransmitChannel, 2U);
        EXPECT_EQ(mockRmt.TxWaitAllDoneCallCount, 0U);
        EXPECT_EQ(mockRmt.LastBufferSize, 6U);
        EXPECT_EQ(mockRmt.LastPayload, grbData);

        ledStrip.WaitUntilDone();

        EXPECT_EQ(mockRmt.TxWaitAllDoneCallCount, 1U);
        EXPECT_EQ(mockRmt.LastChannel, 2U);
        EXPECT_EQ(mockRmt.LastWaitTimeoutMs, 100U);
    }

    TEST_F(Ws2812RmtTest, TransmitBeforeInitializeLogsAndReturnsFalse)
    {
        M90::UnitTests::TestLog log;
        M60::Ws28xx::Ws2812Rmt ledStrip(assertion, 4, 2, 2, mockRmt, &log);
        uint8_t grbData[6] = {};

        EXPECT_FALSE(ledStrip.Transmit(grbData));
        EXPECT_EQ(mockRmt.TransmitCallCount, 0U);
        EXPECT_EQ(log.lastText, "RMT channel not initialized");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);
    }

    TEST_F(Ws2812RmtTest, FailedTransmitLogsAndRetrySucceeds)
    {
        M90::UnitTests::TestLog log;
        M60::Ws28xx::Ws2812Rmt ledStrip(assertion, 4, 2, 2, mockRmt, &log);
        ledStrip.Initialize();
        uint8_t grbData[6] = {};
        mockRmt.TransmitResult = ESP_FAIL;

        EXPECT_FALSE(ledStrip.Transmit(grbData));
        EXPECT_EQ(mockRmt.TransmitCallCount, 3U);
        EXPECT_EQ(log.lastText, "Failed to transmit RMT data");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);

        mockRmt.TransmitResult = ESP_OK;
        EXPECT_TRUE(ledStrip.Transmit(grbData));
        EXPECT_EQ(mockRmt.TransmitCallCount, 4U);
    }

    TEST_F(Ws2812RmtTest, WaitUntilDoneTimeoutLogsAndRetrySucceeds)
    {
        M90::UnitTests::TestLog log;
        M60::Ws28xx::Ws2812Rmt ledStrip(assertion, 4, 2, 2, mockRmt, &log);
        ledStrip.Initialize();
        uint8_t grbData[6] = {};
        EXPECT_TRUE(ledStrip.Transmit(grbData));
        mockRmt.TxWaitAllDoneResult = ESP_FAIL;

        EXPECT_FALSE(ledStrip.WaitUntilDone());
        EXPECT_EQ(mockRmt.TxWaitAllDoneCallCount, 3U);
        EXPECT_EQ(mockRmt.LastWaitTimeoutMs, 100U);
        EXPECT_EQ(log.lastText, "Failed to wait for RMT transmission");
        EXPECT_EQ(log.lastLogLevel, M30::Types::ELogLevel::Error);

        mockRmt.TxWaitAllDoneResult = ESP_OK;
        EXPECT_TRUE(ledStrip.WaitUntilDone());
        EXPECT_EQ(mockRmt.TxWaitAllDoneCallCount, 4U);
    }
}
