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
            uint32_t baudRate,
            uint16_t rxBufferSize,
            uint16_t txBufferSize) override;

        void Send(
            std::span<const std::byte> data) override;
    };
}
