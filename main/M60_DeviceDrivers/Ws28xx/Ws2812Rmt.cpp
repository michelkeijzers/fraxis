// @file Ws2812Rmt.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Ws2812Rmt.hpp"
#include "../../M80_Services/RmtService/RmtService.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"

namespace M60::Ws28xx
{
    Ws2812Rmt::Ws2812Rmt(
        M90::Assert::IAssert& assert,
        uint8_t pin,
        uint8_t rmtChannel,
        uint16_t led_count,
        M80::RmtService::IRmtService& rmtService)
    :
        _assert(assert),
        _pin(pin),
        _rmtChannel(rmtChannel),
        _led_count(led_count),
        _rmtService(rmtService)
    {
        _symbol_buffer.resize(static_cast<size_t>(_led_count) * 24 + 1);
    }

    Ws2812Rmt::~Ws2812Rmt()
    {
        _assert.Equals(
            M30::Types::ETaskId::LedStripsTask, 
            _rmtService.DelEncoder(_rmtChannel),
            ESP_OK, 
            "Failed to delete RMT encoder");

        _assert.Equals(
            M30::Types::ETaskId::LedStripsTask, 
            _rmtService.DelChannel(_rmtChannel),
            ESP_OK,
            "Failed to delete RMT channel");
    }

    void Ws2812Rmt::Initialize()
    {
        using enum M30::Types::ETaskId;

        _assert.Equals(
            LedStripsTask, _rmtService.NewTxChannel(_rmtChannel, _pin), ESP_OK,
            "Failed to create RMT channel");
        _assert.Equals(
            LedStripsTask, _rmtService.Enable(_rmtChannel), ESP_OK,
            "Failed to enable RMT");
        _assert.Equals(
            LedStripsTask, _rmtService.NewSimpleEncoder(_rmtChannel), ESP_OK,
            "Failed to create RMT encoder");
    }

    void Ws2812Rmt::Transmit(
        const uint8_t* grb_data)
    {
        // WS2812 timing (in 10 MHz ticks)
        constexpr uint32_t T0H = 4;   // 0.4 µs
        constexpr uint32_t T0L = 9;   // 0.85 µs
        constexpr uint32_t T1H = 8;   // 0.8 µs
        constexpr uint32_t T1L = 5;   // 0.45 µs

        constexpr uint32_t resetTicks = 300; // > 280 µs

        const size_t symbolCount = _symbol_buffer.size();
        rmt_symbol_word_t* symbols = _symbol_buffer.data();
        _assert.IsNotNullptr(M30::Types::ETaskId::LedStripsTask, symbols, "safeSymbols");
        size_t idx = 0;

        for (uint16_t led = 0; led < _led_count; ++led)
        {
            uint8_t g = grb_data[led * 3 + 0];
            uint8_t r = grb_data[led * 3 + 1];
            uint8_t b = grb_data[led * 3 + 2];

            uint32_t bits = (g << 16) | (r << 8) | b; // NOSONAR ESP32 prefers uint32_t

            for (int bit = 23; bit >= 0; --bit)
            {
                bool one = bits&  (1 << bit);

                symbols[idx].duration0 = one ? T1H : T0H;
                symbols[idx].level0 = 1;
                symbols[idx].duration1 = one ? T1L : T0L;
                symbols[idx].level1 = 0;
                idx++;
            }
        }

        // Reset pulse
        _assert.IsBetween(
            M30::Types::ETaskId::LedStripsTask, 
            static_cast<uint32_t>(idx), 
            0, 
            static_cast<uint32_t>(symbolCount), 
            "idx");

        symbols[idx].duration0 = resetTicks;
        symbols[idx].level0 = 0;
        symbols[idx].duration1 = 0;
        symbols[idx].level1 = 0;

        _assert.IsNotNullptr(
            M30::Types::ETaskId::LedStripsTask, symbols, "symbols buffer is null");

        _assert.Equals(
            M30::Types::ETaskId::LedStripsTask,
            _rmtService.Transmit(
                _rmtChannel, symbols,
                symbolCount * sizeof(rmt_symbol_word_t)),
            ESP_OK,
            "Failed to transmit symbols");
    }

    void Ws2812Rmt::WaitUntilDone()
    {
        constexpr uint32_t RMT_TX_TIMEOUT_MS = 100;
        _assert.Equals(
            M30::Types::ETaskId::LedStripsTask,
            _rmtService.TxWaitAllDone(_rmtChannel, RMT_TX_TIMEOUT_MS),
            ESP_OK,
            "Failed to wait for transmission to complete");
    }
}
