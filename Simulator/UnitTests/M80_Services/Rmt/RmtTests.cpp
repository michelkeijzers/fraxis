// @file RmtTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M80_Services/RmtService/HostRmtService.hpp"
#include "../../../../main/M80_Services/RmtService/IRmtService.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include <array>

namespace M80::RmtTests
{
    TEST(RmtServiceTest, WindowsImplementationSupportsFullLifecycle)
    {
        M90::UnitTests::TestAssert assertion;
        M80::RmtService::HostRmtService implementation{ assertion };
        M80::RmtService::IRmtService& rmt = implementation;
        const std::array<uint32_t, 2> payload{ 0x12345678, 0xABCDEF01 };
        constexpr uint8_t channel = 0;
        constexpr uint8_t pin = 38;

        EXPECT_EQ(rmt.NewTxChannel(channel, pin), ESP_OK);
        EXPECT_EQ(rmt.Enable(channel), ESP_OK);
        const M80::RmtService::BytesEncoderConfig encoderConfig{4, 9, 8, 5};
        EXPECT_EQ(rmt.NewBytesEncoder(channel, encoderConfig), ESP_OK);
        EXPECT_EQ(rmt.Transmit(channel, payload.data(), sizeof(payload)), ESP_OK);
        EXPECT_EQ(rmt.TxWaitAllDone(channel, 100), ESP_OK);
        EXPECT_EQ(rmt.DelEncoder(channel), ESP_OK);
        EXPECT_EQ(rmt.DelChannel(channel), ESP_OK);
    }

    TEST(RmtServiceTest, WindowsImplementationSupportsEveryTxChannel)
    {
        M90::UnitTests::TestAssert assertion;
        M80::RmtService::HostRmtService implementation{ assertion };
        M80::RmtService::IRmtService& rmt = implementation;
        const uint8_t payload[] = { 0xAB };

        EXPECT_EQ(M80::RmtService::IRmtService::NUMBER_OF_CHANNELS, 4U);
        for (uint8_t channel = 0; channel < M80::RmtService::IRmtService::NUMBER_OF_CHANNELS; ++channel)
        {
            EXPECT_EQ(rmt.DelChannel(channel), ESP_OK);
            EXPECT_EQ(rmt.NewTxChannel(channel, static_cast<uint8_t>(30 + channel)), ESP_OK);
            EXPECT_EQ(rmt.Enable(channel), ESP_OK);
            const M80::RmtService::BytesEncoderConfig encoderConfig{4, 9, 8, 5};
            EXPECT_EQ(rmt.NewBytesEncoder(channel, encoderConfig), ESP_OK);
            EXPECT_EQ(rmt.Transmit(channel, payload, sizeof(payload)), ESP_OK);
            EXPECT_EQ(rmt.Transmit(channel, nullptr, 0), ESP_OK);
            EXPECT_EQ(rmt.TxWaitAllDone(channel, 100), ESP_OK);
            EXPECT_EQ(rmt.DelEncoder(channel), ESP_OK);
            EXPECT_EQ(rmt.DelChannel(channel), ESP_OK);
        }
    }
}
