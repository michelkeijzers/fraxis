// @file ButtonStateMachine.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ButtonStateMachine.hpp"
#include <chrono>

namespace M20::Inputs
{
    namespace
    {
        constexpr ButtonStateMachine::TimePoint ToMicroseconds(uint16_t milliseconds)
        {
            return std::chrono::duration_cast<ButtonStateMachine::TimePoint>(
                std::chrono::milliseconds(milliseconds));
        }
    }

    ButtonStateMachine::ButtonStateMachine(const InputSettings& settings)
    :
        _settings(settings.IsValid() ? settings : InputSettings{})
    {
        Reset();
    }

    bool ButtonStateMachine::SetSettings(const InputSettings& settings)
    {
        if (!settings.IsValid())
        {
            return false;
        }

        _settings = settings;
        Reset();
        return true;
    }

    void ButtonStateMachine::Reset()
    {
        _stablePressed = false;
        _candidateActive = false;
        _candidatePressed = false;
        _candidateSince = TimePoint{ 0 };
        _doubleState = EDoubleState::Idle;
        _doubleGapDeadline = TimePoint{ 0 };
        _longPressFired = false;
        _longPressDeadline = TimePoint{ 0 };
        _nextRepeat = TimePoint{ 0 };
        _eventCount = 0;
    }

    void ButtonStateMachine::Update(bool rawPressed, TimePoint now)
    {
        _eventCount = 0;

        if (_settings.kind == EInputKind::Disabled)
        {
            _stablePressed = false;
            _candidateActive = false;
            return;
        }

        if (rawPressed == _stablePressed)
        {
            _candidateActive = false;
        }
        else if (!_candidateActive || (rawPressed != _candidatePressed))
        {
            _candidateActive = true;
            _candidatePressed = rawPressed;
            _candidateSince = now;
        }

        if (_candidateActive && (rawPressed != _stablePressed) &&
            ((now - _candidateSince) >= ToMicroseconds(_settings.debounceMs)))
        {
            _stablePressed = rawPressed;
            _candidateActive = false;

            if (_stablePressed)
            {
                OnStablePress(now);
            }
            else
            {
                OnStableRelease(now);
            }
        }

        UpdateTimers(now);
    }

    bool ButtonStateMachine::IsPressed() const
    {
        return _stablePressed;
    }

    std::span<const EInputEvent> ButtonStateMachine::GetEvents() const
    {
        return std::span<const EInputEvent>(_events.data(), _eventCount);
    }

    void ButtonStateMachine::Emit(EInputEvent event)
    {
        if (_eventCount < _events.size())
        {
            _events[_eventCount] = event;
            ++_eventCount;
        }
    }

    void ButtonStateMachine::OnStablePress(TimePoint now)
    {
        switch (_settings.kind)
        {
        case EInputKind::Disabled:
            break;

        case EInputKind::SinglePress:
            Emit(EInputEvent::Pressed);
            break;

        case EInputKind::DoublePress:
            if (_doubleState == EDoubleState::Idle)
            {
                _doubleState = EDoubleState::FirstDown;
            }
            else if (_doubleState == EDoubleState::WaitingSecond)
            {
                if (now <= _doubleGapDeadline)
                {
                    _doubleState = EDoubleState::SecondDown;
                    Emit(EInputEvent::DoublePress);
                }
                else
                {
                    Emit(EInputEvent::SinglePress);
                    _doubleState = EDoubleState::FirstDown;
                }
            }
            break;

        case EInputKind::LongPress:
        case EInputKind::RepeatLongPress:
            Emit(EInputEvent::Pressed);
            _longPressFired = false;
            _longPressDeadline =
                now + ToMicroseconds(_settings.longPressStartMs);
            _nextRepeat = _longPressDeadline;
            break;
        }
    }

    void ButtonStateMachine::OnStableRelease(TimePoint now)
    {
        switch (_settings.kind)
        {
        case EInputKind::Disabled:
            break;

        case EInputKind::SinglePress:
            Emit(EInputEvent::Released);
            break;

        case EInputKind::DoublePress:
            if (_doubleState == EDoubleState::FirstDown)
            {
                _doubleState = EDoubleState::WaitingSecond;
                _doubleGapDeadline =
                    now + ToMicroseconds(_settings.doublePressGapMs);
            }
            else if (_doubleState == EDoubleState::SecondDown)
            {
                _doubleState = EDoubleState::Idle;
            }
            break;

        case EInputKind::LongPress:
        case EInputKind::RepeatLongPress:
            Emit(EInputEvent::Released);
            _longPressFired = false;
            break;
        }
    }

    void ButtonStateMachine::UpdateTimers(TimePoint now)
    {
        if (_settings.kind == EInputKind::DoublePress)
        {
            if ((_doubleState == EDoubleState::WaitingSecond) &&
                (now >= _doubleGapDeadline))
            {
                Emit(EInputEvent::SinglePress);
                _doubleState = EDoubleState::Idle;
            }
            return;
        }

        if (!_stablePressed)
        {
            return;
        }

        if (((_settings.kind == EInputKind::LongPress) ||
             (_settings.kind == EInputKind::RepeatLongPress)) &&
            !_longPressFired && (now >= _longPressDeadline))
        {
            Emit(EInputEvent::LongPressStart);
            _longPressFired = true;

            if (_settings.kind == EInputKind::RepeatLongPress)
            {
                Emit(EInputEvent::Repeat);
                _nextRepeat = _longPressDeadline +
                    ToMicroseconds(_settings.repeatIntervalMs);
            }
        }

        if ((_settings.kind == EInputKind::RepeatLongPress) &&
            _longPressFired && (now >= _nextRepeat))
        {
            Emit(EInputEvent::Repeat);

            const TimePoint interval = ToMicroseconds(_settings.repeatIntervalMs);
            const TimePoint overdue = now - _nextRepeat;
            const auto intervalsLate = (overdue / interval) + 1;
            _nextRepeat += interval * intervalsLate;
        }
    }
}
