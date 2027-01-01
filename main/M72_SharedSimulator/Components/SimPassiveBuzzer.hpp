// @file SimPassiveBuzzer.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../ISimulatorCanvas.hpp"
#include <cstdint>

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
    class SimPassiveBuzzer
    {
    public:
        SimPassiveBuzzer(
            uint16_t x,
            uint16_t y);

        ~SimPassiveBuzzer();

        SimPassiveBuzzer(
            const SimPassiveBuzzer&) = delete;

        SimPassiveBuzzer& operator=(
            const SimPassiveBuzzer&) = delete;

        SimPassiveBuzzer(
            SimPassiveBuzzer&&) = delete;

        SimPassiveBuzzer& operator=(
            SimPassiveBuzzer&&) = delete;

        void SetPwmService(
            M80::PwmService::IPwmService& pwmService);

        void Update(
            ISimulatorCanvas& canvas);

    private:
        uint16_t _x;

        uint16_t _y;

        M80::PwmService::IPwmService* _pwmService;
    };
}
