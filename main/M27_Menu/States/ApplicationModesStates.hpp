// @file ApplicationModesStates.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M20_Applications/ApplicationCommandsResolver.hpp"
#include "../../M20_Applications/Applications/Application.hpp"
#include <stdint.h>
#include <vector>

namespace M20
{
    class IApplicationCommands;
}

namespace M27::States
{
    class States;

    class ApplicationModesStates
    {
    public:
        ApplicationModesStates(
            States& states, 
            M20::ApplicationCommandsResolver applicationCommandResolver);

        ApplicationModesStates(
            const ApplicationModesStates&) = delete;

        ApplicationModesStates& operator=(
            const ApplicationModesStates&) = delete;

        ApplicationModesStates(
            ApplicationModesStates&&) = delete;

        ApplicationModesStates& operator=(
            ApplicationModesStates&&) = delete;

        ~ApplicationModesStates() = default;

        enum class EApplicationMode : uint8_t
        {
            Start,
            Running,
            Resume,
            Quit,
            Settings,
            Highscores,
            MakeFavorite,
            ResetSettings,
            ResetHighscores,
            ResetNumberOfTimesStarted,
            ResetLastStartTime,
            Last
        };

        static constexpr uint8_t NUMBER_OF_APPLICATION_MODES = 
            static_cast<uint8_t>(EApplicationMode::Last);

        [[nodiscard]] EApplicationMode GetSelectedApplicationMode() const;
        void SetSelectedApplicationMode(
            EApplicationMode applicationMode);

        [[nodiscard]] std::vector<EApplicationMode> GetSelectableApplicationModes() const;

        /// @brief True after the first Reset Highscores press, while the menu
        /// waits for the confirmation press.
        [[nodiscard]] bool IsConfirmResetHighscores() const;

        void ExecuteS040State();

        void FilterSelectableApplicationModes();

        void OnJoystickUp();
        void OnJoystickDown();

        void ProcessApplicationMode();

    private:

        States& _states;

        M20::ApplicationCommandsResolver _applicationCommandsResolver;

        std::vector<EApplicationMode> _selectableApplicationModes;
        EApplicationMode _selectedApplicationMode;

        bool _confirmResetHighscores;
    };
}
