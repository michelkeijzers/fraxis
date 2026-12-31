// @file EspUartService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#include "EspUartService.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include "driver/uart.h"
#include "driver/gpio.h"
#include <cstring>

namespace M80::UartService
{
    EspUartService::EspUartService(
        M90::Assert::IAssert& assert)
    :
        UartService(assert)
    {
        // No functionality required.
    }


    EspUartService::~EspUartService() = default;

    void EspUartService::Initialize(
        uint8_t port,
        uint8_t txPin,
        uint8_t rxPin,
        uint32_t baudRate,
        uint16_t rxBufferSize,
        uint16_t txBufferSize)
    {
        const auto uartPort = static_cast<uart_port_t>(port);
        uart_config_t cfg;
        cfg.baud_rate = static_cast<int>(baudRate);
        cfg.data_bits = UART_DATA_8_BITS;
        cfg.parity = UART_PARITY_DISABLE;
        cfg.stop_bits = UART_STOP_BITS_1;
        cfg.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;
        cfg.source_clk = UART_SCLK_APB;

        uart_param_config(uartPort, &cfg);

        uart_set_pin(
            uartPort,
            static_cast<gpio_num_t>(txPin),
            static_cast<gpio_num_t>(rxPin),
            UART_PIN_NO_CHANGE,
            UART_PIN_NO_CHANGE);

        uart_driver_install(
            uartPort,
            rxBufferSize,   // RX buffer
            txBufferSize,   // TX buffer (software buffer)
            0,
            NULL,
            0
        ); // No initialization needed for now.
    }

    void EspUartService::Send(
        uint8_t port,
        std::span<const std::byte> data)
    {
        GetAssert().IsNotNullptr(M30::Types::ETaskId::DiagnosticsTask, data.data(), "data");
        uart_write_bytes(
            static_cast<uart_port_t>(port), data.data(), data.size());
    }

    std::size_t EspUartService::Receive(
        uint8_t port,
        std::span<std::byte> data)
    {
        if (data.empty())
        {
            return 0u;
        }
        const int readCount = uart_read_bytes(
            static_cast<uart_port_t>(port), data.data(),
            static_cast<uint32_t>(data.size()), 0);
        return (readCount > 0) ? static_cast<std::size_t>(readCount) : 0u;
    }
}

#endif // ESP_PLATFORM
