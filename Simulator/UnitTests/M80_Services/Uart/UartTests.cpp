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

        uart.Initialize(115'200, 128, 128);
        const std::array data{ std::byte{ 0x41 }, std::byte{ 0x42 }, std::byte{ 0x43 } };
        uart.Send(data);
        uart.Send(std::span<const std::byte>{});
    }
}
