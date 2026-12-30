// @file SpiTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M80_Services/SpiService/WindowsSpiService.hpp"
#include "../../../../main/M80_Services/SpiService/ISpiService.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include <array>

namespace M80::SpiTests
{
    TEST(SpiServiceTest, WindowsImplementationCoversTransferAndTransactionOperations)
    {
        M90::UnitTests::TestAssert assertion;
        M80::SpiService::WindowsSpiService implementation{ assertion };
        M80::SpiService::ISpiService& spi = implementation;

        EXPECT_TRUE(spi.IsValidPort(0));
        EXPECT_TRUE(spi.IsValidPort(1));
        EXPECT_FALSE(spi.IsValidPort(2));
        EXPECT_TRUE(spi.ParamConfig(0, 23, 19, 18, 10, 4'000'000));
        EXPECT_TRUE(spi.DriverInstall(0));

        const std::array<uint8_t, 3> output{ 0x11, 0x22, 0x33 };
        std::array<uint8_t, 3> input{};
        EXPECT_TRUE(spi.Transfer(0, output.data(), input.data(), input.size(), 10));
        EXPECT_EQ(input, output);
        input.fill(0xFF);
        EXPECT_TRUE(spi.Transfer(0, nullptr, input.data(), input.size(), 10));
        EXPECT_EQ(input, (std::array<uint8_t, 3>{ 0, 0, 0 }));
        EXPECT_TRUE(spi.Transfer(0, output.data(), nullptr, output.size(), 10));
        EXPECT_TRUE(spi.Write(0, output.data(), output.size(), 10));

        input.fill(0xFF);
        EXPECT_TRUE(spi.Read(0, input.data(), input.size(), 10));
        EXPECT_EQ(input, (std::array<uint8_t, 3>{ 0, 0, 0 }));
        EXPECT_TRUE(spi.Read(0, input.data(), 0, 10));

        void* transaction = spi.TransactionCreate(0, 32);
        EXPECT_EQ(transaction, nullptr);
        EXPECT_TRUE(spi.TransactionAddCommand(transaction, 0x1234, 16));
        EXPECT_TRUE(spi.TransactionAddData(transaction, output.data(), output.size(), false));
        EXPECT_TRUE(spi.TransactionAddData(transaction, nullptr, 0, true));
        EXPECT_TRUE(spi.TransactionExecute(transaction, 10));
        spi.TransactionDelete(transaction);
    }

    TEST(SpiServiceTest, WindowsImplementationSupportsSecondPortAndEmptyTransfers)
    {
        M90::UnitTests::TestAssert assertion;
        M80::SpiService::WindowsSpiService implementation{ assertion };
        M80::SpiService::ISpiService& spi = implementation;

        EXPECT_TRUE(spi.IsValidPort(1));
        EXPECT_TRUE(spi.ParamConfig(1, 11, 13, 12, 10, 1'000'000));
        EXPECT_TRUE(spi.DriverInstall(1));
        EXPECT_TRUE(spi.Transfer(1, nullptr, nullptr, 4, 10));
        uint8_t byte = 0xAA;
        EXPECT_TRUE(spi.Transfer(1, nullptr, &byte, 1, 10));
        EXPECT_EQ(byte, 0);
        EXPECT_TRUE(spi.Write(1, nullptr, 0, 10));
        EXPECT_TRUE(spi.Read(1, &byte, 1, 10));
        EXPECT_EQ(byte, 0);
        EXPECT_EQ(spi.TransactionCreate(1, 0), nullptr);
    }
}
