// @file WindowsUartService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "UartService.hpp"

namespace M80::UartService
{
    class WindowsUartService : public UartService
    {
    public:
        explicit WindowsUartService(
            M90::Assert::IAssert& assert);

        ~WindowsUartService() = default;

    protected:
        void Initialize(
            uint8_t port,
            uint8_t txPin,
            uint8_t rxPin,
            uint32_t baudRate,
            uint16_t rxBufferSize,
            uint16_t txBufferSize) override;

        void Send(
            uint8_t port,
            std::span<const std::byte> data) override;

        std::size_t Receive(
            uint8_t port,
            std::span<std::byte> data) override;
    };
}
