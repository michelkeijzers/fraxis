// @file GdiPassiveBuzzer.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>
#include <Windows.h>

namespace M80::PwmService
{
    class IPwmService;
}

namespace M70::Components
{
    /// @brief Shows the passive buzzer state in the simulator.
    /// @details The square shows if a tone plays. The vertical line moves with
    /// the pitch. The brightness and thickness of the line show the duty cycle,
    /// which is used as volume.
    class GdiPassiveBuzzer
    {
    public:
        GdiPassiveBuzzer(
            uint16_t x,
            uint16_t y);

        ~GdiPassiveBuzzer();

        GdiPassiveBuzzer(
            const GdiPassiveBuzzer&) = delete;

        GdiPassiveBuzzer& operator=(
            const GdiPassiveBuzzer&) = delete;

        GdiPassiveBuzzer(
            GdiPassiveBuzzer&&) = delete;

        GdiPassiveBuzzer& operator=(
            GdiPassiveBuzzer&&) = delete;

        void SetPwmService(
            M80::PwmService::IPwmService& pwmService);

        void Update(
            HDC* hdc);

    private:
        uint16_t _x;

        uint16_t _y;

        M80::PwmService::IPwmService* _pwmService;

        HBRUSH _bezelBrush;

        HBRUSH _backgroundBrush;
    };
}
