// @file States.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "ApplicationModesStates.hpp"
#include "ApplicationSelectionStates.hpp"
#include "GeneralSettingsStates.hpp"
#include "HighscoresStates.hpp"
#include "PlayerIdStates.hpp"
#include "SettingsStates.hpp"
#include "SettingsMenuStates.hpp"
#include "../../M20_Applications/Applications/Application.hpp"
#include "../../M20_Applications/ApplicationCommandsResolver.hpp"
#include "../../M20_Applications/IoStates/JoystickState.hpp"
#include "../../M30_Messages/Types.hpp"
#include <cstdint>
#include <chrono>
#include <vector>

namespace M20
{
    class IApplicationCommands;
}

namespace M20::Nvs
{
    class INvsMenu;
}

namespace M27::States
{
    using M20::Applications::Application;
}

namespace M80::RandomService
{
    class IRandomService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Math
{
    class IMathUtilities;
}

namespace M27::States
{
    class States
    {
    private:
        static constexpr std::chrono::microseconds WELCOME_STATE_TIME = 
            std::chrono::microseconds(2'000'000);

    public:
        enum class EState : uint16_t
        {
            S000_Welcome = 0,
            S010_SelectApplicationType = 10,
            S020_SelectViewMode = 20,
            S021_SelectTag = 21,
            S030_SelectApplication = 30,
            S040_ApplicationMode = 40,
            S050_Highscores = 50,
            S060_SelectPreset = 60,
            S061_SelectSetting = 61,
            S062_EditSetting = 62,
            S070_GeneralSettings = 70,
            S071_EditGeneralSetting = 71,
            S900_SettingInteger = 900,
            S902_SettingEnum = 902,
            S903_EnterPlayerId = 903
        };

        States(
            M20::ApplicationCommandsResolver applicationCommandsResolver,
            M20::Nvs::INvsMenu& nvsMenu,
            M80::RandomService::IRandomService& randomService,
            M90::Assert::IAssert& assert,
            M90::Math::IMathUtilities& mathUtilities,
            M90::Time::ITimeUtilities& timeUtilities);

        States(
            const States&) = default;
    
        States& operator=(
            const States&) = default;
    
        States(
            States&&) = default;
    
        States& operator=(
            States&&) = default;

        ~States() = default;

        [[nodiscard]] ApplicationModesStates& GetApplicationModesStates();
    
        [[nodiscard]] ApplicationSelectionStates& GetApplicationSelectionStates();
    
        [[nodiscard]] HighscoresStates& GetHighscoresStates();

        [[nodiscard]] PlayerIdStates& GetPlayerIdStates();

        [[nodiscard]] SettingsMenuStates& GetSettingsMenuStates();

        [[nodiscard]] const SettingsMenuStates& GetSettingsMenuStates() const;

        [[nodiscard]] GeneralSettingsStates& GetGeneralSettingsStates();

        [[nodiscard]] const GeneralSettingsStates& GetGeneralSettingsStates() const;

        /// @brief True when the Settings row in S010 is selected.
        [[nodiscard]] bool IsGeneralSettingsSelected() const;

        [[nodiscard]] EState GetCurrentState() const;

        /// @brief Opens the presets and settings of the selected application.
        void ShowSettings();

        void SetState(EState newState);

        /// @brief Called when the joystick returns to the center.
        void OnJoystickCentered();

        /// @brief Shows the highscores of the selected application.
        void ShowHighscores();

        /// @brief Clears the stored highscores of all presets of the selected
        /// application. Presets and settings stay.
        void ResetHighscores();

        /// @brief Resets the settings of all presets of the selected
        /// application to their defaults. Presets and highscores stay.
        void ResetSettings();

        /// @brief Returns from the initials entry to the application mode list.
        void ReturnFromPlayerId();

        [[nodiscard]] bool GetSwapFavoriteStatus() const;
    
        [[nodiscard]] uint8_t GetSelectedHighscoreIndex() const;

        bool OnTimePassed();
    
        void OnSystemButtonPressed();
    
        void OnJoystickDirectionChanged(
            M30::Types::EJoystickDirection direction);
    
        void OnJoystickUp();
    
        void OnJoystickRight();
    
        void OnJoystickDown();
    
        void OnJoystickLeft();
    
        void OnJoystickButtonPressed();
    
        bool StartApplication();
    
        void ResumeApplication();
    
        void StopApplication();
    
    private:
        M20::ApplicationCommandsResolver _applicationCommandsResolver;

        ApplicationModesStates _applicationModesStates;
    
        ApplicationSelectionStates _applicationSelectionStates;
    
        HighscoresStates _highscoresStates;

        PlayerIdStates _playerIdStates;
    
        SettingsStates _settingsStates;

        SettingsMenuStates _settingsMenuStates;

        GeneralSettingsStates _generalSettingsStates;

        bool _generalSettingsSelected;

        EState _currentState;
    
        EState _previousState;
    
        std::chrono::microseconds _timeInCurrentState;

        bool _swapFavoriteStatus;

        M90::Math::IMathUtilities& _mathUtilities;

        void SetStateIf(
            bool condition, 
            EState newState);

        void ExecuteCurrentState();

        [[nodiscard]] M20::Applications::EApplicationId GetSelectedApplicationId() const;

        M90::Time::ITimeUtilities& _timeUtilities;
    };
}
