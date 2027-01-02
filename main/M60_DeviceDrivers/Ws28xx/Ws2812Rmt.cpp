// @file Ws2812Rmt.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Ws2812Rmt.hpp"
#include "../../M80_Services/RmtService/IRmtService.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Log/ILog.hpp"
#include "../../M90_Utilities/Retry/Retry.hpp"

namespace M60::Ws28xx
{
Ws2812Rmt::Ws2812Rmt(M90::Assert::IAssert &assert, uint8_t pin,
                     uint8_t rmtChannel, uint16_t led_count,
                     M80::RmtService::IRmtService &rmtService,
                     M90::Log::ILog *log)
    : _assert(assert), _pin(pin), _rmtChannel(rmtChannel),
      _led_count(led_count), _rmtService(rmtService), _log(log),
      _symbol_buffer(static_cast<size_t>(led_count) * 24 + 1),
      _channelCreated(false), _channelEnabled(false), _encoderCreated(false),
      _errorLogged(false)
{
}

Ws2812Rmt::~Ws2812Rmt()
{
    if (_encoderCreated && (_rmtService.DelEncoder(_rmtChannel) != ESP_OK))
    {
        LogError("Failed to delete RMT encoder");
    }
    _encoderCreated = false;

    if (_channelCreated && (_rmtService.DelChannel(_rmtChannel) != ESP_OK))
    {
        LogError("Failed to delete RMT channel");
    }
    _channelCreated = false;
    _channelEnabled = false;
}

void Ws2812Rmt::LogError(const char *message)
{
    if (!_errorLogged && (_log != nullptr))
    {
        _log->Text(M30::Types::ETaskId::LedStripsTask, message,
                   M30::Types::ELogLevel::Error);
        _errorLogged = true;
    }
}

bool Ws2812Rmt::Initialize()
{
    if (!_channelCreated)
    {
        if (_rmtService.NewTxChannel(_rmtChannel, _pin) != ESP_OK)
        {
            LogError("Failed to create RMT channel");
            return false;
        }
        _channelCreated = true;
    }

    if (!_channelEnabled)
    {
        if (_rmtService.Enable(_rmtChannel) != ESP_OK)
        {
            LogError("Failed to enable RMT");
            return false;
        }
        _channelEnabled = true;
    }

    if (!_encoderCreated)
    {
        if (_rmtService.NewSimpleEncoder(_rmtChannel) != ESP_OK)
        {
            LogError("Failed to create RMT encoder");
            return false;
        }
        _encoderCreated = true;
    }

    _errorLogged = false;
    return true;
}

bool Ws2812Rmt::Transmit(const uint8_t *grb_data)
{
    if (!_channelEnabled || !_encoderCreated)
    {
        LogError("RMT channel not initialized");
        return false;
    }

    // WS2812 timing (in 10 MHz ticks)
    constexpr uint32_t T0H = 4; // 0.4 us
    constexpr uint32_t T0L = 9; // 0.85 us
    constexpr uint32_t T1H = 8; // 0.8 us
    constexpr uint32_t T1L = 5; // 0.45 us

    constexpr uint32_t resetTicks = 300; // > 280 us

    const size_t symbolCount = _symbol_buffer.size();
    rmt_symbol_word_t *symbols = _symbol_buffer.data();
    _assert.IsNotNullptr(M30::Types::ETaskId::LedStripsTask, symbols,
                         "symbols buffer is null");
    size_t idx = 0;

    for (uint16_t led = 0; led < _led_count; ++led)
    {
        uint8_t g = grb_data[led * 3 + 0];
        uint8_t r = grb_data[led * 3 + 1];
        uint8_t b = grb_data[led * 3 + 2];

        uint32_t bits =
            (g << 16) | (r << 8) | b; // NOSONAR ESP32 prefers uint32_t

        for (int bit = 23; bit >= 0; --bit)
        {
            bool one = bits & (1 << bit);

            symbols[idx].duration0 =
                static_cast<uint16_t>((one ? T1H : T0H) & 0x7FFFU);
            symbols[idx].level0 = 1;
            symbols[idx].duration1 =
                static_cast<uint16_t>((one ? T1L : T0L) & 0x7FFFU);
            symbols[idx].level1 = 0;
            idx++;
        }
    }

    // Reset pulse
    symbols[idx].duration0 = resetTicks;
    symbols[idx].level0 = 0;
    symbols[idx].duration1 = 0;
    symbols[idx].level1 = 0;

    constexpr uint8_t MAX_TRANSFER_ATTEMPTS = 3;
    const bool transmitted = M90::Retry::Run(
        _errorLogged ? nullptr : _log, M30::Types::ETaskId::LedStripsTask,
        "Failed to transmit RMT symbols", MAX_TRANSFER_ATTEMPTS,
        [&](uint8_t)
        {
            return _rmtService.Transmit(
                       _rmtChannel, symbols,
                       symbolCount * sizeof(rmt_symbol_word_t)) == ESP_OK;
        });
    if (!transmitted)
    {
        _errorLogged = true;
        return false;
    }

    _errorLogged = false;
    return true;
}

bool Ws2812Rmt::WaitUntilDone()
{
    constexpr uint32_t RMT_TX_TIMEOUT_MS = 100;
    constexpr uint8_t MAX_WAIT_ATTEMPTS = 3;
    const bool completed = M90::Retry::Run(
        _errorLogged ? nullptr : _log, M30::Types::ETaskId::LedStripsTask,
        "Failed to wait for RMT transmission", MAX_WAIT_ATTEMPTS,
        [&](uint8_t)
        {
            return _rmtService.TxWaitAllDone(_rmtChannel, RMT_TX_TIMEOUT_MS) ==
                   ESP_OK;
        });
    if (!completed)
    {
        _errorLogged = true;
        return false;
    }

    _errorLogged = false;
    return true;
}
}
