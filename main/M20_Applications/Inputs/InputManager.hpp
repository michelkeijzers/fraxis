// @file InputManager.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "ButtonStateMachine.hpp"
#include "../IEventListener.hpp"
#include <array>
#include <cstddef>
#include <span>

namespace M20::Inputs
{
    /// @brief Feeds raw physical inputs through one debounce state machine
    /// per input and sends the resulting gesture events to a listener.
    class InputManager
    {
    public:
        using TimePoint = ButtonStateMachine::TimePoint;

        static constexpr std::size_t NUMBER_OF_INPUTS =
            M20::Inputs::NUMBER_OF_INPUTS;

        explicit InputManager(M20::IEventListener& listener);

        InputManager(const InputManager&) = delete;

        InputManager& operator=(const InputManager&) = delete;

        InputManager(InputManager&&) = delete;

        InputManager& operator=(InputManager&&) = delete;

        ~InputManager() = default;

        /// @brief Replaces the settings and resets the state of one input.
        /// @return False for an invalid input id or invalid settings.
        bool SetSettings(
            M30::Types::EInputId id,
            const InputSettings& settings);

        /// @brief Replaces the settings of one input.
        /// @details When the input is held, its events are ignored until
        /// the input is released.
        bool SetInput(
            M30::Types::EInputId id,
            const InputSettings& settings);

        /// @brief Replaces all input settings as one group.
        bool SetInputs(std::span<const InputSettings> settings);

        /// @brief Restores the menu input profile.
        bool ResetToMenuProfile();

        [[nodiscard]] InputSettings GetSettings(
            M30::Types::EInputId id) const;

        void HandlePhysicalInput(
            M30::Types::EInputId id,
            bool pressed,
            TimePoint now);

        void Update(TimePoint now);

    private:
        static bool IsValid(M30::Types::EInputId id);

        static std::size_t ToIndex(M30::Types::EInputId id);

        void UpdateInput(std::size_t index, TimePoint now);

        M20::IEventListener& _listener;

        std::array<InputSettings, NUMBER_OF_INPUTS> _settings{};

        std::array<ButtonStateMachine, NUMBER_OF_INPUTS> _machines;

        std::array<bool, NUMBER_OF_INPUTS> _rawPressed{};

        std::array<bool, NUMBER_OF_INPUTS> _ignoreUntilRelease{};
    };
}
