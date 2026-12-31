// @file AutoRun.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M20_Applications/Applications/Application.hpp"
#include "../../M30_Messages/Types.hpp"
#include <cstdint>
#include <string>

namespace M20::Games
{
    class HighscoresRepository;
}

namespace M80::RandomService
{
    class IRandomService;
}

namespace M24::AutoRun
{
    class AutoRun : public M20::Applications::Application
    {
    public:
        AutoRun(
            M20::Applications::Send& send,
            M80::RandomService::IRandomService& randomService,
            M90::String::IStringUtilities& stringUtilities,
            M20::Games::HighscoresRepository& highscoresRepository);

        void Start() override;

        void Resume() override;

        void Tick() override;

        void OnJoystickDirectionChanged(
            M30::Types::EJoystickId id,
            M30::Types::EJoystickDirection direction) override;

        void OnJoystickButtonChanged(
            M30::Types::EJoystickId id,
            bool state) override;

        void OnSystemButtonChanged(
            bool state) override;

    private:
        void ApplySettings();

        void AdvanceSimulation();

        void ApplyBrightness();

        M20::Games::HighscoresRepository& _highscoresRepository;

        uint32_t _step;

        uint32_t _cpTime;

        uint32_t _player1;

        uint32_t _player2;

        uint8_t _brightness;

        uint8_t _speedTenths;

        uint8_t _demoMode;

        bool _showClock;

        std::string _label;

        uint16_t _speedAccumulator;
    };
}
