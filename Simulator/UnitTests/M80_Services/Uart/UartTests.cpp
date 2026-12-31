// @file UartTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M80_Services/UartService/WindowsUartService.hpp"
#include "../../../../main/M80_Services/UartService/IUartService.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include <array>

namespace M80::UartTests
{
    TEST(UartServiceTest, InitializesAndAcceptsDataThroughInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M80::UartService::WindowsUartService implementation{ assertion };
        M80::UartService::IUartService& uart = implementation;

        EXPECT_EQ(&implementation.GetAssert(), &assertion);
        uart.Initialize(0, 43, 44, 115'200, 128, 128);
        EXPECT_EQ(assertion.isNotNullptrCalls, 0);

        const std::array data{ std::byte{ 0x41 }, std::byte{ 0x42 }, std::byte{ 0x43 } };
        uart.Send(0, data);
        EXPECT_EQ(assertion.isNotNullptrCalls, 1);
        EXPECT_EQ(assertion.lastPointer, data.data());

        uart.Send(0, std::span<const std::byte>{});
        EXPECT_EQ(assertion.isNotNullptrCalls, 2);
        EXPECT_EQ(assertion.lastPointer, nullptr);

        std::array<std::byte, 4> received{};
        EXPECT_EQ(uart.Receive(0, received), 0U);
    }
}
