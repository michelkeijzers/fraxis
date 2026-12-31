// @file ButtonStateMachine.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "InputTypes.hpp"
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <span>

namespace M20::Inputs
{
    /// @brief Debounces one physical input and generates its gesture events.
    /// @details Update must be called regularly with the raw active state and
    /// the current monotonic time. Events are valid until the next Update call.
    class ButtonStateMachine
    {
    public:
        using TimePoint = std::chrono::microseconds;

        explicit ButtonStateMachine(const InputSettings& settings = {});

        /// @brief Replaces the settings and resets the state.
        /// @return False when the settings are not valid. The old settings
        /// remain active in that case.
        bool SetSettings(const InputSettings& settings);

        void Update(bool rawPressed, TimePoint now);

        [[nodiscard]] bool IsPressed() const;

        [[nodiscard]] std::span<const EInputEvent> GetEvents() const;

    private:
        enum class EDoubleState : uint8_t
        {
            Idle,
            FirstDown,
            WaitingSecond,
            SecondDown
        };

        InputSettings _settings;
        bool _stablePressed{ false };
        bool _candidateActive{ false };
        bool _candidatePressed{ false };
        TimePoint _candidateSince{ 0 };
        EDoubleState _doubleState{ EDoubleState::Idle };
        TimePoint _doubleGapDeadline{ 0 };
        bool _longPressFired{ false };
        TimePoint _longPressDeadline{ 0 };
        TimePoint _nextRepeat{ 0 };
        std::array<EInputEvent, 4> _events{};
        std::size_t _eventCount{ 0 };

        void Reset();

        void Emit(EInputEvent event);

        void OnStablePress(TimePoint now);

        void OnStableRelease(TimePoint now);

        void UpdateTimers(TimePoint now);
    };
}
