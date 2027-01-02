// @file Ws2812Rmt.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Ws2812Rmt.hpp"
#include "../../M00_System/BuildFlags.hpp"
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
#if FRAXIS_DISABLE_LED_STRIPS
    return false;
#endif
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
        // WS2812 timing (in 10 MHz ticks).
        constexpr uint16_t T0H = 4; // 0.4 us
        constexpr uint16_t T0L = 9; // 0.85 us
        constexpr uint16_t T1H = 8; // 0.8 us
        constexpr uint16_t T1L = 5; // 0.45 us
        const M80::RmtService::BytesEncoderConfig encoderConfig{T0H, T0L, T1H,
                                                                T1L};
        if (_rmtService.NewBytesEncoder(_rmtChannel, encoderConfig) != ESP_OK)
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
#if FRAXIS_DISABLE_LED_STRIPS
    (void)grb_data;
    return false;
#endif
    if (!_channelEnabled || !_encoderCreated)
    {
        LogError("RMT channel not initialized");
        return false;
    }

    _assert.IsNotNullptr(M30::Types::ETaskId::LedStripsTask, grb_data,
                         "grb_data is null");
    const size_t payloadBytes = static_cast<size_t>(_led_count) * 3U;

#if FRAXIS_DISABLE_HARDWARE_RETRIES
    constexpr uint8_t MAX_TRANSFER_ATTEMPTS = 1;
#else
    constexpr uint8_t MAX_TRANSFER_ATTEMPTS = 3;
#endif
    const bool transmitted = M90::Retry::Run(
        _errorLogged ? nullptr : _log, M30::Types::ETaskId::LedStripsTask,
        "Failed to transmit RMT data", MAX_TRANSFER_ATTEMPTS,
        [&](uint8_t)
        {
            return _rmtService.Transmit(_rmtChannel, grb_data, payloadBytes) ==
                   ESP_OK;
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
#if FRAXIS_DISABLE_LED_STRIPS
    return true;
#endif
    constexpr uint32_t RMT_TX_TIMEOUT_MS = 100;
#if FRAXIS_DISABLE_HARDWARE_RETRIES
    constexpr uint8_t MAX_WAIT_ATTEMPTS = 1;
#else
    constexpr uint8_t MAX_WAIT_ATTEMPTS = 3;
#endif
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
