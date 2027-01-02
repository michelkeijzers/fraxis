// @file Application.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../IEventListener.hpp"
#include "../Inputs/InputTypes.hpp"
#include "ApplicationIds.hpp"
#include "IApplication.hpp"
#include "Send.hpp"
#include <optional>
#include <span>
#include <string>

namespace M80::RandomService
{
    class IRandomService;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M20::Inputs
{
    class InputManager;
}

namespace M20::Applications
{
    class Application : public IApplication, public M20::IEventListener
    {
    public:
        Application(
            EApplicationId applicationId,
            Send& send,
            M80::RandomService::IRandomService& randomService,
            M90::String::IStringUtilities& stringUtilities);

        Application(const Application& ) = delete;

        Application& operator=(const Application& ) = delete;

        Application(Application &&) = delete;

        Application& operator=(Application &&) = delete;

        ~Application() override = default;

        M80::RandomService::IRandomService& GetRandom();

        /// @brief Score handed over to the menu when the application quits.
        [[nodiscard]] virtual std::optional<uint32_t> GetPendingHighscore() const;

        [[nodiscard]] bool IsFavorite() const;

        void SetFavorite(bool isFavorite);

        [[nodiscard]] uint32_t GetNumberOfStarts() const;

        void SetNumberOfStarts(uint32_t numberOfStarts);

        [[nodiscard]] uint32_t GetLastStartTime() const;

        void SetLastStartTime(uint32_t lastStartTime);

        [[nodiscard]] EState GetState() const;

        [[nodiscard]] EApplicationId GetApplicationId() const;

        void Start() override;

        void Pause() override;

        void Resume() override;

        void Stop() override;

        Send& GetSend();

        void SetInputManager(Inputs::InputManager* inputManager);

        [[nodiscard]] uint8_t GetVolumeFactorPercentage() const;

        [[nodiscard]] uint8_t GetBrightnessFactorPercentage() const;

        [[nodiscard]] bool IsSoundEnabled() const;

    protected:
        void SetVolumeFactorPercentage(uint8_t percentage);

        void SetBrightnessFactorPercentage(uint8_t percentage);

        void SetSoundEnabled(bool enabled);

        bool SetInput(
            M30::Types::EInputId inputId,
            const Inputs::InputSettings& settings);

        bool SetInputs(std::span<const Inputs::InputSettings> settings);

    private:
        EApplicationId _applicationId;

        Send& _send;

        M80::RandomService::IRandomService& _randomService;

        M90::String::IStringUtilities& _stringUtilities;

        EState _state;

        bool _isFavorite;

        uint32_t _numberOfStarts;

        uint32_t _lastStartTime;

        Inputs::InputManager* _inputManager{ nullptr };

        uint8_t _volumeFactorPercentage;

        uint8_t _brightnessFactorPercentage;

        bool _soundEnabled;

        void DisplayName();
    };
} // namespace M20::Applications
