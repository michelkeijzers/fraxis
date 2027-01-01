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
    constexpr size_t LINE_WIDTH = 20U;
    constexpr uint8_t BALL_STEP_DURATION_TICKS = 50U;
    constexpr uint8_t LOW_MOVE_INTERVAL =
        static_cast<uint8_t>(4U * BALL_STEP_DURATION_TICKS);
    constexpr uint8_t MEDIUM_MOVE_INTERVAL =
        static_cast<uint8_t>(2U * BALL_STEP_DURATION_TICKS);
    constexpr uint8_t HIGH_MOVE_INTERVAL = BALL_STEP_DURATION_TICKS;

    std::string MakeDisplayLine(std::string_view text)
    {
        std::string line(text.substr(0U, LINE_WIDTH));
        line.append(LINE_WIDTH - line.size(), ' ');
        return line;
    }

    uint8_t InitialMoveInterval(uint8_t ballSpeedIndex)
    {
        switch (ballSpeedIndex)
        {
        case 0U:
            return LOW_MOVE_INTERVAL;
        case 2U:
            return HIGH_MOVE_INTERVAL;
        default:
            return MEDIUM_MOVE_INTERVAL;
        }
    }

    constexpr uint16_t TONE_DURATION_TICKS = 150U;
}

static constexpr std::array<IApplication::ETag, 3> TAGS =
{
    IApplication::ETag::Arcade,
    IApplication::ETag::Vertical,
    IApplication::ETag::TwoPlayers
};

namespace M21::Pong
{
    using PanelId = M30::Types::ELedPanelId;
    using ETm1637Id = M30::Types::ETm1637Id;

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
        _player1Lives(0),
        _player2Lives(0),
        _ballX(8),
        _ballY(8),
        _ballDx(-1),
        _ballDy(1),
        _paddle1Top(7),
        _paddle2Top(7),
        _moveInterval(MEDIUM_MOVE_INTERVAL),
        _ballSpeedIndex(1),
        _maxScore(11),
        _maxLives(0),
        _timedSeconds(0),
        _elapsedMs(0),
        _remainingSeconds(0),
        _paddleSize(2),
        _sound(true),
        _volumePercentage(
            M30::Types::PASSIVE_BUZZER_DEFAULT_DUTY_CYCLE_PERCENTAGE),
        _toneTicksRemaining(0),
        _gameOver(false),
        _winner(0),
        _frameValid(false),
        _frame{},
        _playerName("PLAYER")
    {}

    uint32_t Pong::GetPlayer1Score() const { return _player1Score; }

    uint32_t Pong::GetPlayer2Score() const { return _player2Score; }

    int8_t Pong::GetBallX() const { return _ballX; }

    int8_t Pong::GetBallY() const { return _ballY; }

    int32_t Pong::GetMaxScore() const { return _maxScore; }

    uint8_t Pong::GetPaddleSize() const { return _paddleSize; }

    uint8_t Pong::GetPaddle1Top() const
    {
        return static_cast<uint8_t>(_paddle1Top);
    }

    uint8_t Pong::GetPaddle2Top() const
    {
        return static_cast<uint8_t>(_paddle2Top);
    }

    uint8_t Pong::GetPlayer1Lives() const { return _player1Lives; }

    uint8_t Pong::GetPlayer2Lives() const { return _player2Lives; }

    uint8_t Pong::GetRemainingSeconds() const { return _remainingSeconds; }

    uint8_t Pong::GetWinner() const { return _winner; }

    bool Pong::IsGameOver() const { return _gameOver; }

    bool Pong::IsSoundEnabled() const { return _sound; }

    uint8_t Pong::GetVolumePercentage() const { return _volumePercentage; }

    void Pong::ApplySettings()
    {
        auto& repository = GetHighscoresRepository();
        const auto applicationId = GetApplicationId();

        _ballSpeedIndex = 1;
        _paddleSize = 2;
        _maxScore = 11;
        _maxLives = 0;
        _timedSeconds = 0;
        _sound = true;
        _volumePercentage =
            M30::Types::PASSIVE_BUZZER_DEFAULT_DUTY_CYCLE_PERCENTAGE;
        _playerName = "PLAYER";

        if (const auto value =
                repository.GetSetting(applicationId, "Target Score");
            value.has_value())
        {
            _maxScore = std::clamp<int32_t>(
                value->GetInt(),
                static_cast<int32_t>(0),
                static_cast<int32_t>(99));
        }
        if (const auto value =
                repository.GetSetting(applicationId, "Max Lives");
            value.has_value())
        {
            _maxLives = static_cast<uint8_t>(std::clamp<int32_t>(
                value->GetInt(), 0, 10));
        }
        if (const auto value =
                repository.GetSetting(applicationId, "Timed");
            value.has_value())
        {
            _timedSeconds = static_cast<uint16_t>(std::clamp<int32_t>(
                value->GetInt(), 0, 300));
        }
        if (const auto value =
                repository.GetSetting(applicationId, "Ball Speed");
            value.has_value())
        {
            _ballSpeedIndex = static_cast<uint8_t>(std::clamp<int32_t>(
                value->GetEnumIndex(), 0, 3));
        }
        if (const auto value =
                repository.GetSetting(applicationId, "Paddle Size");
            value.has_value())
        {
            const int32_t sizeIndex = std::clamp<int32_t>(
                value->GetEnumIndex(), 0, 2);
            _paddleSize = static_cast<uint8_t>(sizeIndex + 1);
        }
        if (const auto value =
                repository.GetSetting(applicationId, "Sound");
            value.has_value())
        {
            _sound = value->GetBool();
        }
        if (const auto value =
                repository.GetSetting(applicationId, "Volume");
            value.has_value())
        {
            _volumePercentage =
                static_cast<uint8_t>(value->GetEnumValue());
        }
        if (const auto value =
                repository.GetSetting(applicationId, "Player Name");
            value.has_value())
        {
            _playerName.assign(value->GetString());
        }
        _moveInterval = InitialMoveInterval(_ballSpeedIndex);
    }

    void Pong::ResetBall()
    {
        _ballX = 8;
        _ballY = 8;
        _ballDx = -1;
        _ballDy = 1;
        _moveInterval = InitialMoveInterval(_ballSpeedIndex);
    }

    void Pong::ResetRound()
    {
        _tickCount = 0;
        _player1Score = 0;
        _player2Score = 0;
        _player1Lives = _maxLives;
        _player2Lives = _maxLives;
        _elapsedMs = 0;
        _remainingSeconds = static_cast<uint8_t>(_timedSeconds);
        _gameOver = false;
        _winner = 0;
        const int8_t center = static_cast<int8_t>(
            (FIELD_SIZE - _paddleSize) / 2);
        _paddle1Top = center;
        _paddle2Top = center;
        ResetBall();
        _frameValid = false;
    }

    void Pong::DisplayPlayerName()
    {
        GetSend().Line(1, MakeDisplayLine(_playerName));
    }

    void Pong::RenderFrame()
    {
        std::array<Rgb, FIELD_SIZE * FIELD_SIZE> frame{};
        const Rgb paddle1Color{ 0U, 255U, 0U };
        const Rgb paddle2Color{ 0U, 128U, 255U };
        const Rgb ballColor{ 255U, 255U, 255U };

        for (int8_t y = _paddle1Top;
             y < static_cast<int8_t>(_paddle1Top + _paddleSize);
             y++)
        {
            if ((y >= 0) && (y < static_cast<int8_t>(FIELD_SIZE)))
            {
                frame[static_cast<size_t>(y) * FIELD_SIZE] = paddle1Color;
            }
        }
        for (int8_t y = _paddle2Top;
             y < static_cast<int8_t>(_paddle2Top + _paddleSize);
             y++)
        {
            if ((y >= 0) && (y < static_cast<int8_t>(FIELD_SIZE)))
            {
                frame[(static_cast<size_t>(y) * FIELD_SIZE) +
                    (FIELD_SIZE - 1U)] = paddle2Color;
            }
        }
        if ((_ballX >= 0) && (_ballX < static_cast<int8_t>(FIELD_SIZE)) &&
            (_ballY >= 0) && (_ballY < static_cast<int8_t>(FIELD_SIZE)))
        {
            frame[(static_cast<size_t>(_ballY) * FIELD_SIZE) +
                static_cast<size_t>(_ballX)] = ballColor;
        }

        Send& send = GetSend();
        bool changed = !_frameValid;
        for (uint8_t y = 0; y < FIELD_SIZE; y++)
        {
            for (uint8_t x = 0; x < FIELD_SIZE; x++)
            {
                const size_t index =
                    (static_cast<size_t>(y) * FIELD_SIZE) + x;
                const Rgb& pixel = frame[index];
                const Rgb& previous = _frame[index];
                if (_frameValid &&
                    (pixel.red == previous.red) &&
                    (pixel.green == previous.green) &&
                    (pixel.blue == previous.blue))
                {
                    continue;
                }
                _frame[index] = pixel;
                changed = true;
                // Matrix panels use (0, 0) at the left bottom.
                const uint8_t matrixY =
                    static_cast<uint8_t>((FIELD_SIZE - 1U) - y);
                send.Pixel(PanelId::MatrixPlayer1, x, matrixY,
                    pixel.red, pixel.green, pixel.blue);
                send.Pixel(PanelId::MatrixPlayer2, x, matrixY,
                    pixel.red, pixel.green, pixel.blue);
            }
        }
        if (changed)
        {
            send.FrameReady(PanelId::MatrixPlayer1);
            send.FrameReady(PanelId::MatrixPlayer2);
        }
        _frameValid = true;
    }

    void Pong::Start()
    {
        Game::Start();
        ApplySettings();
        ResetRound();
        DisplayPlayerName();
        RenderFrame();
        PlayTone(880);
    }

    void Pong::Pause()
    {
        Game::Pause();
        StopTone();
    }

    void Pong::Stop()
    {
        StopTone();
        Game::Stop();
    }

    void Pong::Resume()
    {
        Game::Resume();
        ApplySettings();
        DisplayPlayerName();
        _frameValid = false;
        RenderFrame();
    }

    bool Pong::IsBallOnPaddle(int8_t paddleTop) const
    {
        return (_ballY >= paddleTop) &&
            (_ballY < static_cast<int8_t>(paddleTop + _paddleSize));
    }

    void Pong::StopTone()
    {
        if (_toneTicksRemaining > 0U)
        {
            _toneTicksRemaining = 0U;
            using enum M30::Types::EPassiveBuzzerId;
            GetSend().BuzzerStop(SystemPassiveBuzzer);
        }
    }

    void Pong::PlayTone(uint32_t frequency)
    {
        if (!_sound)
        {
            return;
        }
        using enum M30::Types::EPassiveBuzzerId;
        Send& send = GetSend();
        send.BuzzerDutyCycle(SystemPassiveBuzzer, _volumePercentage);
        send.BuzzerFrequency(SystemPassiveBuzzer, frequency);
        send.BuzzerPlay(SystemPassiveBuzzer);
        if (_toneTicksRemaining == 0U)
        {
            _toneTicksRemaining = TONE_DURATION_TICKS;
        }
    }

    void Pong::FinishGame(uint8_t winner)
    {
        if (_gameOver)
        {
            return;
        }
        _gameOver = true;
        _winner = winner;
        if (winner == 1U)
        {
            ReportHighscore(_player1Score);
        }
        else if (winner == 2U)
        {
            ReportHighscore(_player2Score);
        }

        std::string_view text = "DRAW";
        if (winner == 1U)
        {
            text = "PLAYER 1 WINS";
        }
        else if (winner == 2U)
        {
            text = "PLAYER 2 WINS";
        }
        GetSend().Line(2, MakeDisplayLine(text));
        PlayTone(440);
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
        else if (_ballY >= static_cast<int8_t>(FIELD_SIZE))
        {
            _ballY = static_cast<int8_t>(FIELD_SIZE - 2U);
            _ballDy = -1;
            PlayTone(880);
        }

        if (_ballX < 0)
        {
            if (IsBallOnPaddle(_paddle1Top))
            {
                _ballX = 0;
                _ballDx = 1;
                if (_ballSpeedIndex == 3U)
                {
                    _moveInterval = HIGH_MOVE_INTERVAL;
                }
                PlayTone(880);
                return;
            }

            _player2Score++;
            if ((_maxLives > 0U) && (_player1Lives > 0U))
            {
                --_player1Lives;
            }
            PlayTone(440);
            if (((_maxScore > 0) &&
                    (_player2Score >= static_cast<uint32_t>(_maxScore))) ||
                ((_maxLives > 0U) && (_player1Lives == 0U)))
            {
                FinishGame(2);
                return;
            }
            ResetBall();
            return;
        }

        if (_ballX >= static_cast<int8_t>(FIELD_SIZE))
        {
            if (IsBallOnPaddle(_paddle2Top))
            {
                _ballX = static_cast<int8_t>(FIELD_SIZE - 1U);
                _ballDx = -1;
                if (_ballSpeedIndex == 3U)
                {
                    _moveInterval = HIGH_MOVE_INTERVAL;
                }
                PlayTone(880);
                return;
            }

            _player1Score++;
            if ((_maxLives > 0U) && (_player2Lives > 0U))
            {
                --_player2Lives;
            }
            PlayTone(440);
            if (((_maxScore > 0) &&
                    (_player1Score >= static_cast<uint32_t>(_maxScore))) ||
                ((_maxLives > 0U) && (_player2Lives == 0U)))
            {
                FinishGame(1);
                return;
            }
            ResetBall();
        }
    }

    void Pong::Tick()
    {
        if (GetState() != IApplication::EState::Running)
        {
            return;
        }

        if (_toneTicksRemaining > 0U)
        {
            --_toneTicksRemaining;
            if (_toneTicksRemaining == 0U)
            {
                using enum M30::Types::EPassiveBuzzerId;
                GetSend().BuzzerStop(SystemPassiveBuzzer);
            }
        }

        Send& send = GetSend();
        send.Tm1637Enable(ETm1637Id::CentralPanel, true);
        send.Tm1637Enable(ETm1637Id::Player1, true);
        send.Tm1637Enable(ETm1637Id::Player2, true);

        send.Value(ETm1637Id::Player1, _player1Score);
        send.Value(ETm1637Id::Player2, _player2Score);
        if (_timedSeconds > 0U)
        {
            send.Time(
                ETm1637Id::CentralPanel,
                static_cast<uint8_t>(_remainingSeconds / 60U),
                static_cast<uint8_t>(_remainingSeconds % 60U));
        }

        if (_gameOver)
        {
            return;
        }

        if (_timedSeconds > 0U)
        {
            _elapsedMs++;
            if (_elapsedMs >= 1000U)
            {
                _elapsedMs = 0;
                if (_remainingSeconds > 0U)
                {
                    --_remainingSeconds;
                }
                if (_remainingSeconds == 0U)
                {
                    uint8_t winner = 3U;
                    if (_player1Score > _player2Score)
                    {
                        winner = 1U;
                    }
                    else if (_player2Score > _player1Score)
                    {
                        winner = 2U;
                    }
                    FinishGame(winner);
                    return;
                }
            }
        }

        _tickCount++;
        if ((_tickCount % _moveInterval) == 0U)
        {
            MoveBall();
        }
        if (!_gameOver)
        {
            RenderFrame();
        }
    }

    void Pong::OnJoystickDirectionChanged(
        M30::Types::EJoystickId id,
        M30::Types::EJoystickDirection direction)
    {
        if (_gameOver)
        {
            return;
        }
        int8_t& paddleTop = (id == M30::Types::EJoystickId::Player1)
            ? _paddle1Top
            : _paddle2Top;
        const int8_t maximumTop = static_cast<int8_t>(
            FIELD_SIZE - _paddleSize);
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
