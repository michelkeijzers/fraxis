// @file Pong.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Pong.hpp"
#include "../../M20_Applications/Games/HighscoresRepository.hpp"
#include "../../M20_Applications/ApplicationsManager.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M80_Services/RandomService/RandomService.hpp"
#include "../../M90_Utilities/Time/TimeUtilities.hpp"
#include <algorithm>
#include <array>
#include <cstddef>

using M20::Applications::EApplicationId;
using M20::Applications::IApplication;
using M20::Applications::Send;
using M20::Games::Game;

namespace
{
    constexpr int8_t FIELD_WIDTH = 10;
    constexpr int8_t FIELD_HEIGHT = 8;
    constexpr size_t LINE_WIDTH = 20U;

    std::string MakeDisplayLine(std::string_view text)
    {
        std::string line(text.substr(0U, LINE_WIDTH));
        line.append(LINE_WIDTH - line.size(), ' ');
        return line;
    }
}

static constexpr std::array<IApplication::ETag, 3> TAGS =
{
    IApplication::ETag::Arcade,
    IApplication::ETag::Vertical,
    IApplication::ETag::TwoPlayers
};

namespace M21::Pong
{
    Pong::Pong(
        M20::Applications::Send& send,
        M80::RandomService::IRandomService& randomService,
        M90::String::IStringUtilities& stringUtilities,
        M20::Games::HighscoresRepository& highscoresRepository)
    :
        Game(EApplicationId::Pong, send, randomService, stringUtilities,
            highscoresRepository),
        _tickCount(0),
        _player1Score(0),
        _player2Score(0),
        _ballX(5),
        _ballY(3),
        _ballDx(-1),
        _ballDy(1),
        _paddle1Top(1),
        _paddle2Top(1),
        _moveInterval(2),
        _maxScore(5),
        _paddleSize(5),
        _sound(true),
        _playerName("PLAYER")
    {}

    uint32_t Pong::GetPlayer1Score() const { return _player1Score; }

    uint32_t Pong::GetPlayer2Score() const { return _player2Score; }

    int8_t Pong::GetBallX() const { return _ballX; }

    int8_t Pong::GetBallY() const { return _ballY; }

    int32_t Pong::GetMaxScore() const { return _maxScore; }

    uint8_t Pong::GetPaddleSize() const { return _paddleSize; }

    bool Pong::IsSoundEnabled() const { return _sound; }

    void Pong::ApplySettings()
    {
        auto& repository = GetHighscoresRepository();
        const auto applicationId = GetApplicationId();

        _moveInterval = 2;
        _maxScore = 5;
        _paddleSize = 5;
        _sound = true;
        _playerName = "PLAYER";

        if (const auto value =
                repository.GetSetting(applicationId, "Ball Speed");
            value.has_value())
        {
            switch (value->GetEnumIndex())
            {
            case 0:
                _moveInterval = 4;
                break;
            case 2:
                _moveInterval = 1;
                break;
            default:
                _moveInterval = 2;
                break;
            }
        }
        if (const auto value =
                repository.GetSetting(applicationId, "Max Score");
            value.has_value())
        {
            _maxScore = std::clamp<int32_t>(
                value->GetInt(),
                static_cast<int32_t>(1),
                static_cast<int32_t>(20));
        }
        if (const auto value =
                repository.GetSetting(applicationId, "Paddle Size");
            value.has_value())
        {
            _paddleSize = static_cast<uint8_t>(std::clamp<int32_t>(
                value->GetInt(), 1, static_cast<int32_t>(FIELD_HEIGHT)));
        }
        if (const auto value =
                repository.GetSetting(applicationId, "Sound");
            value.has_value())
        {
            _sound = value->GetBool();
        }
        if (const auto value =
                repository.GetSetting(applicationId, "Player Name");
            value.has_value())
        {
            _playerName.assign(value->GetString());
        }
    }

    void Pong::ResetRound()
    {
        _tickCount = 0;
        _player1Score = 0;
        _player2Score = 0;
        _ballX = 5;
        _ballY = 3;
        _ballDx = -1;
        _ballDy = 1;
        const int8_t center = static_cast<int8_t>(
            (FIELD_HEIGHT - _paddleSize) / 2);
        _paddle1Top = center;
        _paddle2Top = center;
    }

    void Pong::DisplayPlayerName()
    {
        GetSend().Line(1, MakeDisplayLine(_playerName));
    }

    void Pong::Start()
    {
        Game::Start();
        ApplySettings();
        ResetRound();
        DisplayPlayerName();
    }

    void Pong::Resume()
    {
        Game::Resume();
        ApplySettings();
        DisplayPlayerName();
    }

    bool Pong::IsBallOnPaddle(int8_t paddleTop) const
    {
        return (_ballY >= paddleTop) &&
            (_ballY < static_cast<int8_t>(paddleTop + _paddleSize));
    }

    void Pong::PlayTone(uint32_t frequency)
    {
        if (!_sound)
        {
            return;
        }
        using enum M30::Types::EPassiveBuzzerId;
        Send& send = GetSend();
        send.BuzzerFrequency(SystemPassiveBuzzer, frequency);
        send.BuzzerPlay(SystemPassiveBuzzer);
    }

    void Pong::MoveBall()
    {
        _ballX = static_cast<int8_t>(_ballX + _ballDx);
        _ballY = static_cast<int8_t>(_ballY + _ballDy);

        if (_ballY < 0)
        {
            _ballY = 1;
            _ballDy = 1;
            PlayTone(880);
        }
        else if (_ballY >= FIELD_HEIGHT)
        {
            _ballY = static_cast<int8_t>(FIELD_HEIGHT - 2);
            _ballDy = -1;
            PlayTone(880);
        }

        bool scored = false;
        if (_ballX < 0)
        {
            if (IsBallOnPaddle(_paddle1Top))
            {
                _ballX = 0;
                _ballDx = 1;
                PlayTone(880);
            }
            else
            {
                _player2Score++;
                scored = true;
            }
        }
        else if (_ballX >= FIELD_WIDTH)
        {
            if (IsBallOnPaddle(_paddle2Top))
            {
                _ballX = static_cast<int8_t>(FIELD_WIDTH - 1);
                _ballDx = -1;
                PlayTone(880);
            }
            else
            {
                _player1Score++;
                scored = true;
            }
        }

        if (!scored)
        {
            return;
        }

        PlayTone(440);
        if ((_player1Score >= static_cast<uint32_t>(_maxScore)) ||
            (_player2Score >= static_cast<uint32_t>(_maxScore)))
        {
            _player1Score = 0;
            _player2Score = 0;
        }
        _ballX = 5;
        _ballY = 3;
        _ballDx = -1;
        _ballDy = 1;
    }

    void Pong::Tick()
    {
        if (GetState() != IApplication::EState::Running)
        {
            return;
        }

        Send& send = GetSend();
        using enum M30::Types::ETm1637Id;
        send.Tm1637Enable(CentralPanel, true);
        send.Tm1637Enable(Player1, true);
        send.Tm1637Enable(Player2, true);

        send.Value(Player1, _player1Score);
        send.Value(Player2, _player2Score);

        _tickCount++;
        if ((_tickCount % _moveInterval) == 0U)
        {
            MoveBall();
        }
    }

    void Pong::OnJoystickDirectionChanged(
        M30::Types::EJoystickId id,
        M30::Types::EJoystickDirection direction)
    {
        int8_t& paddleTop = (id == M30::Types::EJoystickId::Player1)
            ? _paddle1Top
            : _paddle2Top;
        const int8_t maximumTop = static_cast<int8_t>(
            FIELD_HEIGHT - _paddleSize);
        if (direction == M30::Types::EJoystickDirection::Up)
        {
            paddleTop = static_cast<int8_t>(
                std::max<int8_t>(0, static_cast<int8_t>(paddleTop - 1)));
        }
        else if (direction == M30::Types::EJoystickDirection::Down)
        {
            paddleTop = static_cast<int8_t>(
                std::min<int8_t>(maximumTop,
                    static_cast<int8_t>(paddleTop + 1)));
        }
    }

    void Pong::OnJoystickButtonChanged(
        M30::Types::EJoystickId /*id*/,
        bool /*state*/)
    {
        // No actions required.
    }

    void Pong::OnSystemButtonChanged(
        bool /*state*/)
    {
        // No actions required.
    }
}
