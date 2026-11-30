// @file RmtTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M80_Services/Rmt/WindowsRmt.hpp"
#include "../../../../main/M80_Services/Rmt/IRmt.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include <array>

namespace M80::RmtTests
{
    TEST(RmtServiceTest, WindowsImplementationSupportsFullLifecycle)
    {
        M90::UnitTests::TestAssert assertion;
        M80::Rmt::WindowsRmt implementation{ assertion };
        M80::Rmt::IRmt& rmt = implementation;
        const std::array<uint32_t, 2> payload{ 0x12345678, 0xABCDEF01 };

        EXPECT_EQ(rmt.NewTxChannel(4), ESP_OK);
        EXPECT_EQ(rmt.Enable(), ESP_OK);
        EXPECT_EQ(rmt.NewSimpleEncoder(), ESP_OK);
        EXPECT_EQ(rmt.Transmit(payload.data(), sizeof(payload)), ESP_OK);
        EXPECT_EQ(rmt.TxWaitAllDone(), ESP_OK);
        EXPECT_EQ(rmt.DelEncoder(), ESP_OK);
        EXPECT_EQ(rmt.DelChannel(), ESP_OK);
    }
}
