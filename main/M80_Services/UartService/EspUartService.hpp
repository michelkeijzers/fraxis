// @file EspUartService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#pragma once

#include "UartService.hpp"

namespace M90::Assert
{
    class IAssert;
}

namespace M80::UartService
{
    class EspUartService : public UartService
    {
    public:
        explicit EspUartService(
            M90::Assert::IAssert& assert);

        EspUartService(
            const EspUartService&) = delete;

        EspUartService& operator=(
            const EspUartService&) = delete;

        EspUartService(
            EspUartService&&) = delete;

        EspUartService& operator=(
            EspUartService&&) = delete;

        ~EspUartService() override;

    protected:
        void Initialize(
            uint32_t baudRate,
            uint16_t rxBufferSize,
            uint16_t txBufferSize) override;

        void Send(
            std::span<const std::byte> data) override;
    };
}

#endif // ESP_PLATFORM
