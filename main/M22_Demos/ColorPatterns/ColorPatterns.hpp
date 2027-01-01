// @file ColorPatterns.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M20_Applications/Applications/Application.hpp"
#include "../../M30_Messages/Types.hpp"
#include <array>
#include <cstdint>

namespace M20::Games
{
    class HighscoresRepository;
}

namespace M80::RandomService
{
    class IRandomService;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M22::ColorPatterns
{
    /// @brief Color Patterns demo. Renders animated color patterns on the
    /// 5x72 LED strips and both 16x16 LED matrices.
    class ColorPatterns : public M20::Applications::Application
    {
    public:
        enum class EPattern : uint8_t
        {
            Rainbow = 0,
            Plasma,
            Ripple,
            Fire,
            MatrixRain,
            SnakeRace,
            Galaxy,
            KnightRider,
            Stroboscope,
            Starfield,
            BouncingBalls,
            Count
        };

        enum class EPalette : uint8_t
        {
            Spectrum = 0,
            Fire,
            Ocean,
            Neon,
            Pastel,
            Monochrome,
            Cyberpunk,
            Count
        };

        enum class EDensity : uint8_t
        {
            Low = 0,
            Medium,
            High,
            Ultra,
            Count
        };

        enum class EDirection : uint8_t
        {
            Forward = 0,
            Reverse,
            Bounce,
            Radial,
            Count
        };

        ColorPatterns(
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

        [[nodiscard]] EPattern GetPattern() const;

        [[nodiscard]] EPalette GetPalette() const;

        [[nodiscard]] uint8_t GetSpeedPercent() const;

        [[nodiscard]] EDensity GetDensity() const;

        [[nodiscard]] EDirection GetDirection() const;

        [[nodiscard]] uint8_t GetBrightness() const;

        [[nodiscard]] uint16_t GetAutoCycleSeconds() const;

        [[nodiscard]] bool IsPaused() const;

    private:
        static constexpr uint8_t STRIP_WIDTH = 72U;
        static constexpr uint8_t STRIP_HEIGHT = 5U;
        static constexpr uint8_t MATRIX_SIZE = 16U;

        void ApplySettings();

        void ApplyBrightness();

        void UpdateStatusLcd();

        void ResetPatternState();

        void UpdateFire(uint8_t* heat, uint8_t width, uint8_t height);

        void RenderFrame();

        void AdvanceFrame();

        void SelectPattern(int8_t delta);

        void SelectPalette(int8_t delta);

        void SelectDensity(int8_t delta);

        void ChangeSpeed(int8_t delta);

        void RandomizeParameters();

        void ResetParameters();

        void TogglePaused();

        void OnPatternChanged();

        M20::Games::HighscoresRepository& _highscoresRepository;

        std::array<uint8_t, STRIP_WIDTH * STRIP_HEIGHT> _stripHeat;

        std::array<uint8_t, MATRIX_SIZE * MATRIX_SIZE> _matrixHeat;

        uint32_t _frame;

        uint32_t _tickCount;

        uint16_t _frameAccumulator;

        uint16_t _frameIntervalMs;

        uint16_t _autoCycleTicks;

        uint16_t _j2HoldTicks;

        uint32_t _lastJ2ReleaseTick;

        uint32_t _seed;

        uint32_t _lastFireFrame;

        uint8_t _pattern;

        uint8_t _palette;

        uint8_t _speedPercent;

        uint8_t _density;

        uint8_t _direction;

        uint8_t _brightness;

        uint16_t _autoCycleSeconds;

        bool _paused;

        bool _j2ButtonDown;

        bool _j2LongFired;

        bool _hasJ2Release;

        bool _fireValid;
    };
}
