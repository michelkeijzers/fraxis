// @file WindowsUartService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "WindowsUartService.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include <cstring>

namespace M80::UartService
{
    WindowsUartService::WindowsUartService(
        M90::Assert::IAssert& assert)
    :
        UartService(assert)
    {
        // No functionality required.
    }

    void WindowsUartService::Initialize(
        uint8_t /* port */,
        uint8_t /* txPin */,
        uint8_t /* rxPin */,
        uint32_t /* baudRate */,
        uint16_t /* rxBufferSize */,
        uint16_t /* txBufferSize */)
    {
        // No initialization needed.
    }

    void WindowsUartService::Send(
        uint8_t /* port */,
        std::span<const std::byte> data)
    {
        GetAssert().IsNotNullptr(M30::Types::ETaskId::DiagnosticsTask, (void*)data.data(), "data");
        // NOSONAR TODO UART // NOSONAR S1135: Complete TODO
    }

    std::size_t WindowsUartService::Receive(
        uint8_t /* port */,
        std::span<std::byte> /* data */)
    {
        // The Windows simulator has no UART input.
        return 0u;
    }
}
