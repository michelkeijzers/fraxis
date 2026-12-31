// @file IUartService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

namespace M80::UartService
{
    class IUartService
    {
    public:
        virtual ~IUartService() = default;

        virtual void Initialize(
            uint8_t port,
            uint8_t txPin,
            uint8_t rxPin,
            uint32_t baudRate,
            uint16_t rxBufferSize,
            uint16_t txBufferSize) = 0;

        virtual void Send(
            uint8_t port,
            std::span<const std::byte> data) = 0;

        virtual std::size_t Receive(
            uint8_t port,
            std::span<std::byte> data) = 0;
    };
}
