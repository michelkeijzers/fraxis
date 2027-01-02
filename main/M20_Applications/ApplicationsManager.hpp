// @file ApplicationsManager.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IApplicationCommands.hpp"
#include "../M27_Menu/MenuApplication.hpp"
#include "../M30_Messages/Types.hpp"
#include "../M40_DomainModels/I2c/IoPins/IJoystick.hpp"
#include "ApplicationArena.hpp"
#include "Applications/Application.hpp"
#include "Applications/ApplicationIds.hpp"
#include "Applications/ApplicationsInfo.hpp"
#include "ApplicationsFactory.hpp"
#include "IEventListener.hpp"
#include "Inputs/InputManager.hpp"
#include "Inputs/JoystickDirectionResolver.hpp"
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <vector>

namespace M27
{
    class MenuApplication;
}

namespace M27::Renderer
{
    class IStatesRenderer;
}

namespace M80::RandomService
{
    class IRandomService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Container
{
    class IContainerUtilities;
}

namespace M90::Math
{
    class IMathUtilities;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M20::Queues
{
    class QueueWriters;
}

namespace M20::Nvs
{
    class NvsSettings;
    class NvsApplicationsInfo;
} // namespace M20::Nvs

namespace M20::Games
{
    class HighscoresRepository;
}

namespace M20
{
    class ApplicationsTask;

    class ApplicationsManager : public IEventListener, public IApplicationCommands
    {
    public:
        struct ApplicationInfo
        {
            M20::Applications::EApplicationId id;
            const char *name;
        };

        ApplicationsManager(
            M20::Applications::Send& send,
            M20::Nvs::NvsSettings& nvsSettings,
            M27::MenuApplication& menuApplication,
            M80::RandomService::IRandomService& randomService,
            M90::Assert::IAssert& assert,
            M90::String::IStringUtilities& stringUtilities);

        ApplicationsManager(
            const ApplicationsManager&) = default;

        ApplicationsManager& operator=(
            const ApplicationsManager&) = default;

        ApplicationsManager(
            ApplicationsManager &&) = default;

        ApplicationsManager& operator=(
            ApplicationsManager &&) = default;

        ~ApplicationsManager() override = default;

        void Initialize();

        ApplicationsFactory::Result CreateApplication(
            M20::Applications::EApplicationId applicationId);

        [[nodiscard]] M20::Applications::Send& GetSend();

        M20::Queues::QueueWriters& GetQueueWriters();

        void SetQueueWriters(
            M20::Queues::QueueWriters& queueWriters);

        void SetNvsApplicationsInfo(
            M20::Nvs::NvsApplicationsInfo& nvsApplicationsInfo);

        void SetHighscoresRepository(
            M20::Games::HighscoresRepository& highscoresRepository);

        M20::Games::HighscoresRepository& GetHighscoresRepository();

        void RequestHighscores(
            M20::Applications::EApplicationId applicationId) override;

        [[nodiscard]] M20::Games::EHighscoresStatus GetHighscoresStatus(
            M20::Applications::EApplicationId applicationId) const override;

        [[nodiscard]] const M20::Games::Highscores& GetHighscores(
            M20::Applications::EApplicationId applicationId) const override;

        void ResetHighscores(
            M20::Applications::EApplicationId applicationId) override;

        void ResetSettings(
            M20::Applications::EApplicationId applicationId) override;

        [[nodiscard]] std::optional<uint32_t> GetPendingHighscore() const override;

        void SubmitHighscore(
            M20::Applications::EApplicationId applicationId,
            std::string_view name,
            uint32_t score) override;

        [[nodiscard]] const M20::Settings::Presets& GetPresets(
            M20::Applications::EApplicationId applicationId) const override;

        [[nodiscard]] M20::Settings::Presets& EditPresets(
            M20::Applications::EApplicationId applicationId) override;

        void StorePresets(
            M20::Applications::EApplicationId applicationId) override;

        [[nodiscard]] uint8_t Get7SegmentsBrightness() const override;

        void Set7SegmentsBrightness(uint8_t brightness) override;

        [[nodiscard]] uint8_t GetLedStripsBrightness() const override;

        void SetLedStripsBrightness(uint8_t brightness) override;

        [[nodiscard]] uint8_t GetBuzzerVolume() const override;

        void SetBuzzerVolume(uint8_t volume) override;

        [[nodiscard]] bool GetSoundEnabled() const override;

        void SetSoundEnabled(bool enabled) override;

        [[nodiscard]] bool GetLcdBacklightEnabled() const override;

        void SetLcdBacklightEnabled(bool enabled) override;

        void ResetSystemSettings() override;

        void PlayBuzzerPreview(uint8_t volume) override;

        void StopBuzzerPreview() override;

        void OnJoystickDirectionChanged(
            M30::Types::EJoystickId joystickId,
            M30::Types::EJoystickDirection direction) override;

        void OnJoystickButtonChanged(
            M30::Types::EJoystickId joystickId,
            bool state) override;

        void OnSystemButtonChanged(
            bool state) override;

        void OnInputEvent(
            M30::Types::EInputId inputId,
            Inputs::EInputEvent event) override;

        void HandlePhysicalInput(
            M30::Types::EInputId inputId,
            bool pressed,
            Inputs::InputManager::TimePoint now);

        void UpdateInputs(Inputs::InputManager::TimePoint now);

        bool SetInput(
            M30::Types::EInputId inputId,
            const Inputs::InputSettings& settings);

        bool SetInputs(std::span<const Inputs::InputSettings> settings);

        bool ResetToMenuProfile();

        [[nodiscard]] Inputs::InputSettings GetInputSettings(
            M30::Types::EInputId inputId) const;

        [[nodiscard]] Inputs::InputManager& GetInputManager();

        void Run();

        M20::IoStates::IoStates& GetIoStates();

        M20::Applications::Application *GetActiveApplication() override;

        void SetActiveApplication(
            M20::Applications::Application& application);

        [[nodiscard]] bool IsPaused() const override;

        void StartApplication(
            M20::Applications::EApplicationId applicationId) override;

        void PauseApplication() override;

        void ResumeApplication() override;

        void StopApplication(
            M20::Applications::EApplicationId applicationId) override;

        M20::Nvs::NvsSettings& GetNvsSettings();

        void SyncNvsSettings() override;

        /// @brief Reads the system settings from NVS and applies them to the
        /// device.
        void ReadNvsSettings();

        M20::Nvs::NvsApplicationsInfo& GetNvsApplicationsInfo();

        void SyncNvsApplicationsInfo() override;

        M27::MenuApplication& GetMenuApplication();

        [[nodiscard]] bool IsMenuApplicationActive() const;

    private:
        ApplicationArena _applicationArena;

        M20::Applications::Send& _send;

        M20::Queues::QueueWriters *_queueWriters = nullptr;

        M20::Nvs::NvsSettings& _nvsSettings;

        M20::Nvs::NvsApplicationsInfo *_nvsApplicationsInfo = nullptr;

        M20::Games::HighscoresRepository *_highscoresRepository = nullptr;

        M20::IoStates::IoStates _ioStates;

        Inputs::InputManager _inputManager;

        Inputs::JoystickDirectionResolver _directionResolver;

        M20::Applications::Application *_activeApplication = nullptr;

        M27::MenuApplication& _menuApplication;

        M80::RandomService::IRandomService& _randomService;

        M90::Assert::IAssert& _assert;

        M90::String::IStringUtilities& _stringUtilities;

        bool _isPaused;

        uint8_t _appliedBrightnessFactorPercentage;

        void (*_destroyFunction)(M20::Applications::Application *);

        void DisableTm1637Displays();

        void ResetLeds();

        void ClearLedStrips();

        void SyncIoDirectionsFromResolver();

        void ApplySystemSettings();

        void Apply7SegmentsBrightness();

        void ApplyLedStripsBrightness();

        void ApplyActiveApplicationOutputFactorsIfChanged();

        void ApplyBuzzerVolume();

        void ApplyLcdBacklight();
    };
} // namespace M20
