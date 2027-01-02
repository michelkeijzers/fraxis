// @file Ws2812Rmt.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IWs2812Rmt.hpp"
#include <vector>

namespace M80::RmtService
{
    class IRmtService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M60::Ws28xx
{
    class Ws2812Rmt : public IWs2812Rmt
    {
    public:
        Ws2812Rmt(
            M90::Assert::IAssert& assert,
            uint8_t pin,
            uint8_t rmtChannel,
            uint16_t led_count,
            M80::RmtService::IRmtService& rmtService,
            M90::Log::ILog* log = nullptr);

        Ws2812Rmt(
            const Ws2812Rmt&) = delete;
        
        Ws2812Rmt& operator=(
            const Ws2812Rmt&) = delete;
        
        Ws2812Rmt(
            Ws2812Rmt&&) = delete;
        
        Ws2812Rmt& operator=(
            Ws2812Rmt&&) = delete;

        ~Ws2812Rmt() override;

        bool Initialize() override;

        bool Transmit(
            const uint8_t* grb_data) override;

        bool WaitUntilDone() override;

    private:
        using rmt_symbol_word_t = struct {
            uint32_t duration0 : 15;
            uint32_t level0 : 1;
            uint32_t duration1 : 15;
            uint32_t level1 : 1;
        };

        void LogError(
            const char* message);

        M90::Assert::IAssert& _assert;

        uint8_t _pin;

        uint8_t _rmtChannel;
        
        uint16_t _led_count;
        
        M80::RmtService::IRmtService& _rmtService;

        M90::Log::ILog* _log;

        std::vector<rmt_symbol_word_t> _symbol_buffer;

        bool _channelCreated;

        bool _channelEnabled;

        bool _encoderCreated;

        bool _errorLogged;
    };
}
