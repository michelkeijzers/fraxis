// @file UartService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../Service.hpp"
#include "IUartService.hpp" 

namespace M90::Assert
{
    class IAssert;
}

namespace M80::UartService
{
    class UartService : public Service, public IUartService
    {
    public:
        explicit UartService(
            M90::Assert::IAssert& assert);

        UartService(
            const UartService&) = delete;

        UartService& operator=(
            const UartService&) = delete;

        UartService(
            UartService&&) = delete;

        UartService& operator=(
            UartService&&) = delete;

        virtual ~UartService() = default;

        void Initialize(
            uint8_t port,
            uint8_t txPin,
            uint8_t rxPin,
            uint32_t baudRate,
            uint16_t rxBufferSize,
            uint16_t txBufferSize) override = 0;

        void Send(
            uint8_t port,
            std::span<const std::byte> data) override = 0;

        std::size_t Receive(
            uint8_t port,
            std::span<std::byte> data) override = 0;
    };
}
