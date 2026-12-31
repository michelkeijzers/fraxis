// @file Pong.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "../../M20_Applications/Games/Game.hpp"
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

namespace M21::Pong
{
    class Pong : public M20::Games::Game
    {
    public:
        Pong(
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

        [[nodiscard]] uint32_t GetPlayer1Score() const;

        [[nodiscard]] uint32_t GetPlayer2Score() const;

        [[nodiscard]] int8_t GetBallX() const;

        [[nodiscard]] int8_t GetBallY() const;

        [[nodiscard]] int32_t GetMaxScore() const;

        [[nodiscard]] uint8_t GetPaddleSize() const;

        [[nodiscard]] bool IsSoundEnabled() const;

    private:
        void ApplySettings();

        void ResetRound();

        void DisplayPlayerName();

        void MoveBall();

        void PlayTone(uint32_t frequency);

        [[nodiscard]] bool IsBallOnPaddle(int8_t paddleTop) const;

        uint32_t _tickCount;

        uint32_t _player1Score;

        uint32_t _player2Score;

        int8_t _ballX;

        int8_t _ballY;

        int8_t _ballDx;

        int8_t _ballDy;

        int8_t _paddle1Top;

        int8_t _paddle2Top;

        uint8_t _moveInterval;

        int32_t _maxScore;

        uint8_t _paddleSize;

        bool _sound;

        std::string _playerName;
    };
}
