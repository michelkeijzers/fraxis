// @file States.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "ApplicationModesStates.hpp"
#include "ApplicationSelectionStates.hpp"
#include "HighscoresStates.hpp"
#include "SettingsStates.hpp"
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
    
        // [[nodiscard]] HighscoresStates& GetHighscoresStates(); // NOSONAR VCR001 TODO highscores

        [[nodiscard]] EState GetCurrentState() const;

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
        static constexpr uint8_t MAX_HIGH_SCORES_ENTRIES = 10;

        M20::ApplicationCommandsResolver _applicationCommandsResolver;

        ApplicationModesStates _applicationModesStates;
    
        ApplicationSelectionStates _applicationSelectionStates;
    
        HighscoresStates _highscoresStates;
    
        SettingsStates _settingsStates;

        EState _currentState;
    
        EState _previousState;
    
        std::chrono::microseconds _timeInCurrentState;

        /// @details although std::set is a better type functionally, it can cause heap 
        /// fragmentation.
        uint8_t _selectedHighscoreIndex;

        bool _swapFavoriteStatus;

        M90::Math::IMathUtilities& _mathUtilities;

        void SetStateIf(
            bool condition, 
            EState newState);

        void SetState(
            EState newState);

        void ExecuteCurrentState();

        M90::Time::ITimeUtilities& _timeUtilities;
    };
}
