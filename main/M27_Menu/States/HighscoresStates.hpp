// @file HighscoresStates.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M20_Applications/ApplicationCommandsResolver.hpp"
#include "../../M20_Applications/Applications/ApplicationIds.hpp"
#include "../../M20_Applications/Games/Highscores.hpp"
#include <cstdint>

namespace M27::States
{
    class States;

    class HighscoresStates
    {
    public:
        HighscoresStates(
            States& states,
            M20::ApplicationCommandsResolver applicationCommandsResolver);

        HighscoresStates(
            const HighscoresStates&) = delete;

        HighscoresStates& operator=(
            const HighscoresStates&) = delete;

        HighscoresStates(
            HighscoresStates&&) = delete;

        HighscoresStates& operator=(
            HighscoresStates&&) = delete;

        ~HighscoresStates() = default;

        /// @brief Prepares the list for an application and starts loading it.
        void Enter(
            M20::Applications::EApplicationId applicationId);

        void OnJoystickUp();

        void OnJoystickDown();

        [[nodiscard]] M20::Applications::EApplicationId GetApplicationId() const;

        [[nodiscard]] uint8_t GetSelectedIndex() const;

        [[nodiscard]] M20::Games::EHighscoresStatus GetStatus() const;

        [[nodiscard]] const M20::Games::Highscores& GetHighscores() const;

        /// @brief True when the load status or the number of entries changed.
        [[nodiscard]] bool HasStateChanged();

    private:
        States& _states;

        M20::ApplicationCommandsResolver _applicationCommandsResolver;

        M20::Applications::EApplicationId _applicationId;

        uint8_t _selectedIndex;

        M20::Games::EHighscoresStatus _lastStatus;

        uint8_t _lastCount;
    };
}
