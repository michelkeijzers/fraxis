// @file Pong.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M20_Applications/Games/Game.hpp"
#include "../../M30_Messages/Types.hpp"

#include <array>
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

namespace M21::Pong
{
    class Pong : public M20::Games::Game
    {
    public:
        static constexpr uint8_t FIELD_SIZE = 16U;

        Pong(
            M20::Applications::Send& send,
            M80::RandomService::IRandomService& randomService,
            M90::String::IStringUtilities& stringUtilities,
            M20::Games::HighscoresRepository& highscoresRepository);

        void Start() override;

        void Resume() override;

        void Pause() override;

        void Stop() override;

        void Tick() override;

        void OnJoystickDirectionChanged(
            M30::Types::EJoystickId id,
            M30::Types::EJoystickDirection direction) override;

        void OnJoystickButtonChanged(
            M30::Types::EJoystickId id,
            bool state) override;

        void OnSystemButtonChanged(
            bool state) override;

        [[nodiscard]] uint32_t GetPlayer1Score() const;

        [[nodiscard]] uint32_t GetPlayer2Score() const;

        [[nodiscard]] int8_t GetBallX() const;

        [[nodiscard]] int8_t GetBallY() const;

        [[nodiscard]] int32_t GetMaxScore() const;

        [[nodiscard]] uint8_t GetPaddleSize() const;

        [[nodiscard]] uint8_t GetPaddle1Top() const;

        [[nodiscard]] uint8_t GetPaddle2Top() const;

        [[nodiscard]] uint8_t GetPlayer1Lives() const;

        [[nodiscard]] uint8_t GetPlayer2Lives() const;

        [[nodiscard]] uint8_t GetRemainingSeconds() const;

        /// @brief 0 = no winner, 1 = player 1, 2 = player 2, 3 = draw.
        [[nodiscard]] uint8_t GetWinner() const;

        [[nodiscard]] bool IsGameOver() const;

        [[nodiscard]] bool IsSoundEnabled() const;

        [[nodiscard]] uint8_t GetVolumePercentage() const;

    private:
        struct Rgb
        {
            uint8_t red;
            uint8_t green;
            uint8_t blue;
        };

        void ApplySettings();

        void ResetRound();

        void ResetBall();

        void DisplayPlayerName();

        void RenderFrame();

        void MoveBall();

        void FinishGame(uint8_t winner);

        void PlayTone(uint32_t frequency);

        void StopTone();

        [[nodiscard]] bool IsBallOnPaddle(int8_t paddleTop) const;

        uint32_t _tickCount;

        uint32_t _player1Score;

        uint32_t _player2Score;

        uint8_t _player1Lives;

        uint8_t _player2Lives;

        int8_t _ballX;

        int8_t _ballY;

        int8_t _ballDx;

        int8_t _ballDy;

        int8_t _paddle1Top;

        int8_t _paddle2Top;

        uint8_t _moveInterval;

        uint8_t _ballSpeedIndex;

        int32_t _maxScore;

        uint8_t _maxLives;

        uint16_t _timedSeconds;

        uint32_t _elapsedMs;

        uint8_t _remainingSeconds;

        uint8_t _paddleSize;

        bool _sound;

        uint8_t _volumePercentage;

        uint16_t _toneTicksRemaining;

        bool _gameOver;

        uint8_t _winner;

        bool _frameValid;

        std::array<Rgb, FIELD_SIZE * FIELD_SIZE> _frame;

        std::string _playerName;
    };
}
