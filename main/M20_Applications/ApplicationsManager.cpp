// @file ApplicationsManager.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only


#include "ApplicationsManager.hpp"
#include "Nvs/INvsMenu.hpp"
#include "../M21_Games/Pong/Pong.hpp"
#include "../M24_Utilities/AutoRun/AutoRun.hpp"
#include "../M27_Menu/MenuApplication.hpp"
#include "../M30_Messages/Types.hpp"
#include "../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../M81_RtosServices/RtosService/RtosService.hpp"
#include "../M81_RtosServices/RtosTask/RtosTask.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include "../M90_Utilities/Log/ILog.hpp"
#include "../M90_Utilities/String/IStringUtilities.hpp"
#include "ApplicationArena.hpp"
#include "Applications/ApplicationIds.hpp"
#include "Games/HighscoresRepository.hpp"
#include "Applications/Send.hpp"
#include "ApplicationsFactory.hpp"
#include "ApplicationsTask.hpp"
#include "Inputs/InputProfiles.hpp"
#include "Queues/QueueWriters.hpp"
#include "Queues/LedStripsQueueWriter.hpp"
#include "Queues/PassiveBuzzerQueueWriter.hpp"
#include "Queues/SevenSegmentsDisplaysQueueWriter.hpp"
#include <cstdint>

namespace M20
{
    namespace
    {
        using EInputId = M30::Types::EInputId;
        using EJoystickId = M30::Types::EJoystickId;
        constexpr uint32_t BUZZER_PREVIEW_FREQUENCY_HZ = 1000U;

        bool TryGetJoystickButton(
            EInputId inputId,
            EJoystickId& joystickId)
        {
            switch (inputId)
            {
            case EInputId::Player1JoystickButton:
                joystickId = EJoystickId::Player1;
                return true;

            case EInputId::Player2JoystickButton:
                joystickId = EJoystickId::Player2;
                return true;

            default:
                return false;
            }
        }

        uint8_t ScalePercentage(
            uint8_t value,
            uint8_t factorPercentage,
            uint8_t maximum)
        {
            const uint32_t scaled =
                (static_cast<uint32_t>(value) * factorPercentage + 50U) / 100U;
            return static_cast<uint8_t>(
                (scaled > maximum) ? maximum : scaled);
        }
    }

    ApplicationsManager::ApplicationsManager(
        M20::Applications::Send& send,
        M20::Nvs::NvsSettings& nvsSettings,
        M27::MenuApplication& menuApplication,
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities)
    :
        _applicationArena(),
        _send(send),
        _queueWriters(nullptr),
        _nvsSettings(nvsSettings),
        _nvsApplicationsInfo(nullptr),
        _highscoresRepository(nullptr),
        _ioStates(),
        _inputManager(*this),
        _directionResolver(),
        _activeApplication(nullptr),
        _menuApplication(menuApplication),
        _randomService(randomService),
        _assert(assert),
        _stringUtilities(stringUtilities),
        _isPaused(false),
        _appliedBrightnessFactorPercentage(100U),
        _destroyFunction(nullptr)
    {
        _menuApplication.SetInputManager(&_inputManager);
        ResetToMenuProfile();
    }

    void ApplicationsManager::Initialize()
    {
        ResetToMenuProfile();
        _send.SetQueueWriters(GetQueueWriters());
        _menuApplication.Start();
    }

    M20::Applications::Send& ApplicationsManager::GetSend()
    {
        return _send;
    }

    M20::Queues::QueueWriters& ApplicationsManager::GetQueueWriters()
    {
        return *_queueWriters;
    }

    ApplicationsFactory::Result
    ApplicationsManager::CreateApplication(
        M20::Applications::EApplicationId applicationId)
    {
        return ApplicationsFactory::Create(
            applicationId, _send, _applicationArena, _randomService, _assert,
            _stringUtilities, GetHighscoresRepository());
    }

    void ApplicationsManager::SetQueueWriters(M20::Queues::QueueWriters& queueWriters)
    {
        _queueWriters = &queueWriters;
    }

    void ApplicationsManager::OnJoystickDirectionChanged(
        M30::Types::EJoystickId id,
        M30::Types::EJoystickDirection direction)
    {
        _ioStates.GetJoystickState(id).SetDirection(direction);
        if ((_activeApplication == nullptr) || _isPaused)
        {
            _menuApplication.OnJoystickDirectionChanged(id, direction);
        }
        else
        {
            _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                                 _activeApplication, "_activeApplication");
            _activeApplication->OnJoystickDirectionChanged(id, direction);
            ApplyActiveApplicationOutputFactorsIfChanged();
        }
    }

    void
    ApplicationsManager::OnJoystickButtonChanged(
        M30::Types::EJoystickId id,
        bool state)
    {
        _ioStates.GetJoystickState(id).SetButtonState(state);
        if ((_activeApplication == nullptr) || _isPaused)
        {
            _menuApplication.OnJoystickButtonChanged(id, state);
        }
        else
        {
            _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                                 _activeApplication, "_activeApplication");
            _activeApplication->OnJoystickButtonChanged(id, state);
            ApplyActiveApplicationOutputFactorsIfChanged();
        }
    }

    /// @brief  System button always goes to menu application.
    /// @param state
    void ApplicationsManager::OnSystemButtonChanged(
        bool state)
    {
        _ioStates.GetSystemButtonState().SetState(state);
        _menuApplication.OnSystemButtonChanged(state);
    }

    void ApplicationsManager::OnInputEvent(
        M30::Types::EInputId inputId,
        Inputs::EInputEvent event)
    {
        const Inputs::InputSettings settings =
            _inputManager.GetSettings(inputId);
        const bool isLegacyEvent =
            (settings.kind == Inputs::EInputKind::SinglePress) &&
            ((event == Inputs::EInputEvent::Pressed) ||
             (event == Inputs::EInputEvent::Released));

        if (isLegacyEvent)
        {
            const bool state = (event == Inputs::EInputEvent::Pressed);
            if (_directionResolver.IsDirectionInput(inputId))
            {
                const auto change =
                    _directionResolver.OnInputEvent(inputId, event);
                if (change.has_value())
                {
                    OnJoystickDirectionChanged(
                        change->joystickId,
                        change->direction);
                }
            }
            else if (EJoystickId joystickId{};
                     TryGetJoystickButton(inputId, joystickId))
            {
                OnJoystickButtonChanged(joystickId, state);
            }
            else if (inputId == EInputId::SystemButton)
            {
                OnSystemButtonChanged(state);
            }
        }

        if ((inputId == M30::Types::EInputId::SystemButton) ||
            (_activeApplication == nullptr) || _isPaused)
        {
            _menuApplication.OnInputEvent(inputId, event);
        }
        else
        {
            _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                                 _activeApplication, "_activeApplication");
            _activeApplication->OnInputEvent(inputId, event);
            ApplyActiveApplicationOutputFactorsIfChanged();
        }
    }

    void ApplicationsManager::HandlePhysicalInput(
        M30::Types::EInputId inputId,
        bool pressed,
        Inputs::InputManager::TimePoint now)
    {
        _inputManager.HandlePhysicalInput(inputId, pressed, now);
    }

    void ApplicationsManager::UpdateInputs(
        Inputs::InputManager::TimePoint now)
    {
        _inputManager.Update(now);
    }

    bool ApplicationsManager::SetInput(
        M30::Types::EInputId inputId,
        const Inputs::InputSettings& settings)
    {
        if (!_inputManager.SetInput(inputId, settings))
        {
            return false;
        }

        _directionResolver.ClearInput(inputId);
        SyncIoDirectionsFromResolver();
        return true;
    }

    bool ApplicationsManager::SetInputs(
        std::span<const Inputs::InputSettings> settings)
    {
        if (!_inputManager.SetInputs(settings))
        {
            return false;
        }

        _directionResolver.Reset();
        SyncIoDirectionsFromResolver();
        return true;
    }

    bool ApplicationsManager::ResetToMenuProfile()
    {
        if (!_inputManager.SetInputs(Inputs::InputProfiles::GetMenuSettings()))
        {
            return false;
        }

        _directionResolver.Reset();
        SyncIoDirectionsFromResolver();
        return true;
    }

    Inputs::InputSettings ApplicationsManager::GetInputSettings(
        M30::Types::EInputId inputId) const
    {
        return _inputManager.GetSettings(inputId);
    }

    Inputs::InputManager& ApplicationsManager::GetInputManager()
    {
        return _inputManager;
    }

    void ApplicationsManager::SyncIoDirectionsFromResolver()
    {
        using enum M30::Types::EJoystickId;
        _ioStates.GetJoystickState(Player1).SetDirection(
            _directionResolver.GetDirection(Player1));
        _ioStates.GetJoystickState(Player2).SetDirection(
            _directionResolver.GetDirection(Player2));
    }

    void ApplicationsManager::Run()
    {
        if (_activeApplication == nullptr)
        {
            _menuApplication.Tick();
        }
        else
        {
            _activeApplication->Tick();
            ApplyActiveApplicationOutputFactorsIfChanged();
        }
    }

    M20::IoStates::IoStates& ApplicationsManager::GetIoStates()
    {
        return _ioStates;
    }

    M20::Applications::Application *ApplicationsManager::GetActiveApplication()
    {
        return _activeApplication;
    }

    void ApplicationsManager::SetActiveApplication(
        M20::Applications::Application& application)
    {
        ResetToMenuProfile();
        _activeApplication = &application;
        _activeApplication->SetInputManager(&_inputManager);
        _activeApplication->GetSend().SetQueueWriters(*_queueWriters);
        ApplySystemSettings();
    }

    bool ApplicationsManager::IsPaused() const
    {
        return _isPaused;
    }

    void ApplicationsManager::PauseApplication()
    {
        if (_activeApplication)
        {
            _activeApplication->Pause();
            _isPaused = true;
            ResetToMenuProfile();
        }
    }

    void ApplicationsManager::ResumeApplication()
    {
        _isPaused = false;
        ResetToMenuProfile();
        if (_activeApplication)
        {
            _activeApplication->Resume();
        }
        ApplySystemSettings();
    }

    void ApplicationsManager::StartApplication(
        M20::Applications::EApplicationId applicationId)
    {
        if (applicationId != M20::Applications::EApplicationId::Menu)
        {
            if (_activeApplication && _destroyFunction)
            {
                _activeApplication->Stop();
                _destroyFunction(_activeApplication);
                _activeApplication = nullptr;
                _destroyFunction = nullptr;
            }

            auto result = CreateApplication(applicationId);

            _activeApplication = result.application;
            _destroyFunction = result.destroyFunction;
            if (_activeApplication)
            {
                _activeApplication->SetInputManager(&_inputManager);
            }
        }

        ResetToMenuProfile();

        if (_activeApplication)
        {
            _activeApplication->Start();
        }

        ApplySystemSettings();
        _isPaused = false;
    }

    void ApplicationsManager::StopApplication(
        M20::Applications::EApplicationId applicationId)
    {
        if ((applicationId != M20::Applications::EApplicationId::Menu) && _activeApplication)
        {
            _activeApplication->Stop();

            if (_destroyFunction)
            {
                _destroyFunction(_activeApplication);
                _destroyFunction = nullptr;
            }

            _activeApplication = nullptr;
        }

        _isPaused = false;
        ResetToMenuProfile();

        DisableTm1637Displays();
        ResetLeds();
        ClearLedStrips();

        StartApplication(M20::Applications::EApplicationId::Menu);

        DisableTm1637Displays();
        ResetLeds();
        ClearLedStrips();
    }

    /// @brief Disabled TM1637 displays. Always called by menu application.
    void ApplicationsManager::DisableTm1637Displays()
    {
        M20::Applications::Send& send = _menuApplication.GetSend();
        using enum M30::Types::ETm1637Id;
        send.Tm1637Enable(CentralPanel, false);
        send.Tm1637Enable(Player1, false);
        send.Tm1637Enable(Player2, false);

        send.Value(CentralPanel, 0);
        send.Value(Player1, 0);
        send.Value(Player2, 0);
    }

    /// @brief Resets leds (not from LED strips). Always called by menu
    /// application.
    void ApplicationsManager::ResetLeds()
    {
        M20::Applications::Send& send = _menuApplication.GetSend();
        using enum M30::Types::ELedId;
        send.Led(Player1, false);
        send.Led(Player2, false);
        send.Led(PlayPause, false);
        send.Led(Select, false);
        send.Led(Setup, false);
    }

    /// @brief Clears LED strips. Always called by menu application.
    void ApplicationsManager::ClearLedStrips()
    {
        M20::Applications::Send& send = _menuApplication.GetSend();
        const auto clearPanel =
            [&send](M30::Types::ELedPanelId panelId,
                    uint8_t width,
                    uint8_t height)
            {
                for (uint8_t x = 0; x < width; x++)
                {
                    for (uint8_t y = 0; y < height; y++)
                    {
                        send.Pixel(panelId, x, y, 0, 0, 0);
                    }
                }
            };
        using PanelId = M30::Types::ELedPanelId;
        clearPanel(
            PanelId::Strips5x72,
            M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LEDS_PER_LED_STRIP,
            M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LED_STRIPS);
        clearPanel(
            PanelId::MatrixPlayer1,
            M40::LedStrips::LedStripsDomainModel::LED_MATRIX_SIZE,
            M40::LedStrips::LedStripsDomainModel::LED_MATRIX_SIZE);
        clearPanel(
            PanelId::MatrixPlayer2,
            M40::LedStrips::LedStripsDomainModel::LED_MATRIX_SIZE,
            M40::LedStrips::LedStripsDomainModel::LED_MATRIX_SIZE);
    }

    void ApplicationsManager::ReadNvsSettings()
    {
        _nvsSettings.Read();
        ApplySystemSettings();
    }

    void ApplicationsManager::SyncNvsSettings()
    {
        _nvsSettings.Sync();
    }

    M20::Nvs::NvsSettings& ApplicationsManager::GetNvsSettings()
    {
        return _nvsSettings;
    }

    uint8_t ApplicationsManager::Get7SegmentsBrightness() const
    {
        return _nvsSettings.Get7SegmentsBrightness();
    }

    void ApplicationsManager::Set7SegmentsBrightness(uint8_t brightness)
    {
        _nvsSettings.Set7SegmentsBrightness(brightness);
        Apply7SegmentsBrightness();
    }

    uint8_t ApplicationsManager::GetLedStripsBrightness() const
    {
        return _nvsSettings.GetLedStripsBrightness();
    }

    void ApplicationsManager::SetLedStripsBrightness(uint8_t brightness)
    {
        _nvsSettings.SetLedStripsBrightness(brightness);
        ApplyLedStripsBrightness();
    }

    uint8_t ApplicationsManager::GetBuzzerVolume() const
    {
        return _nvsSettings.GetBuzzerVolume();
    }

    void ApplicationsManager::SetBuzzerVolume(uint8_t volume)
    {
        _nvsSettings.SetBuzzerVolume(volume);
        ApplyBuzzerVolume();
    }

    bool ApplicationsManager::GetSoundEnabled() const
    {
        return _nvsSettings.GetSoundEnabled();
    }

    void ApplicationsManager::SetSoundEnabled(bool enabled)
    {
        _nvsSettings.SetSoundEnabled(enabled);
        ApplyBuzzerVolume();
    }

    bool ApplicationsManager::GetLcdBacklightEnabled() const
    {
        return _nvsSettings.GetLcdBacklightEnabled();
    }

    void ApplicationsManager::SetLcdBacklightEnabled(bool enabled)
    {
        _nvsSettings.SetLcdBacklightEnabled(enabled);
        ApplyLcdBacklight();
    }

    void ApplicationsManager::ResetSystemSettings()
    {
        _nvsSettings.ResetSystemSettings();
        ApplySystemSettings();
        SyncNvsSettings();
    }

    void ApplicationsManager::ApplySystemSettings()
    {
        Apply7SegmentsBrightness();
        ApplyLedStripsBrightness();
        ApplyBuzzerVolume();
        ApplyLcdBacklight();
    }

    void ApplicationsManager::Apply7SegmentsBrightness()
    {
        if (_queueWriters == nullptr)
        {
            return;
        }
        auto& writer = _queueWriters->GetSevenSegmentsDisplaysQueueWriter();
        const uint8_t factor = (_activeApplication != nullptr)
            ? _activeApplication->GetBrightnessFactorPercentage()
            : 100U;
        const uint8_t brightness = ScalePercentage(
            _nvsSettings.Get7SegmentsBrightness(), factor, 7U);
        for (uint8_t index = 0;
             index < static_cast<uint8_t>(M30::Types::ETm1637Id::Last);
             ++index)
        {
            writer.SendTm1637Brightness(
                static_cast<M30::Types::ETm1637Id>(index), brightness);
        }
    }

    void ApplicationsManager::ApplyLedStripsBrightness()
    {
        if (_queueWriters != nullptr)
        {
            const uint8_t factor = (_activeApplication != nullptr)
                ? _activeApplication->GetBrightnessFactorPercentage()
                : 100U;
            _appliedBrightnessFactorPercentage = factor;
            _queueWriters->GetLedStripsQueueWriter().SendLedStripsBrightness(
                ScalePercentage(
                    _nvsSettings.GetLedStripsBrightness(), factor, 100U));
        }
    }

    void ApplicationsManager::ApplyActiveApplicationOutputFactorsIfChanged()
    {
        if ((_activeApplication == nullptr) || (_queueWriters == nullptr))
        {
            return;
        }
        if (_activeApplication->GetBrightnessFactorPercentage() ==
            _appliedBrightnessFactorPercentage)
        {
            return;
        }
        Apply7SegmentsBrightness();
        ApplyLedStripsBrightness();
    }

    void ApplicationsManager::ApplyBuzzerVolume()
    {
        if (_queueWriters != nullptr)
        {
            uint8_t dutyCycle = 0;
            const bool soundEnabled = _nvsSettings.GetSoundEnabled() &&
                ((_activeApplication == nullptr) ||
                 _activeApplication->IsSoundEnabled());
            if (soundEnabled)
            {
                const uint8_t factor = (_activeApplication != nullptr)
                    ? _activeApplication->GetVolumeFactorPercentage()
                    : 100U;
                dutyCycle = ScalePercentage(
                    _nvsSettings.GetBuzzerVolume(), factor,
                    M30::Types::PASSIVE_BUZZER_MAX_DUTY_CYCLE_PERCENTAGE);
            }
            _queueWriters->GetPassiveBuzzerQueueWriter().SendDutyCycle(
                M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer,
                dutyCycle);
        }
    }

    void ApplicationsManager::ApplyLcdBacklight()
    {
        if (_queueWriters != nullptr)
        {
            _queueWriters->GetI2cOutputQueueWriter()
                .SendLcd2004BacklightEnabled(
                    _nvsSettings.GetLcdBacklightEnabled());
        }
    }

    void ApplicationsManager::PlayBuzzerPreview(uint8_t volume)
    {
        if (_queueWriters == nullptr)
        {
            return;
        }
        if (volume > M30::Types::PASSIVE_BUZZER_MAX_DUTY_CYCLE_PERCENTAGE)
        {
            volume = M30::Types::PASSIVE_BUZZER_MAX_DUTY_CYCLE_PERCENTAGE;
        }
        if (!_nvsSettings.GetSoundEnabled())
        {
            volume = 0;
        }
        auto& writer = _queueWriters->GetPassiveBuzzerQueueWriter();
        writer.SendFrequency(
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer,
            BUZZER_PREVIEW_FREQUENCY_HZ);
        writer.SendDutyCycle(
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer, volume);
        writer.SendPlay(M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer);
    }

    void ApplicationsManager::StopBuzzerPreview()
    {
        if (_queueWriters == nullptr)
        {
            return;
        }
        _queueWriters->GetPassiveBuzzerQueueWriter().SendStop(
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer);
    }

    M20::Nvs::NvsApplicationsInfo& ApplicationsManager::GetNvsApplicationsInfo()
    {
        _assert.IsNotNullptr(
            M30::Types::ETaskId::ApplicationsTask, _nvsApplicationsInfo, "_nvsApplicationsInfo");
        return *_nvsApplicationsInfo;
    }

    void ApplicationsManager::SyncNvsApplicationsInfo()
    {
        _assert.IsNotNullptr(
            M30::Types::ETaskId::ApplicationsTask, _nvsApplicationsInfo, "_nvsApplicationsInfo");
        _nvsApplicationsInfo->Sync();
    }

    void ApplicationsManager::SetNvsApplicationsInfo(
        M20::Nvs::NvsApplicationsInfo& nvsApplicationsInfo)
    {
        _nvsApplicationsInfo = &nvsApplicationsInfo;
    }

    void ApplicationsManager::SetHighscoresRepository(
        M20::Games::HighscoresRepository& highscoresRepository)
    {
        _highscoresRepository = &highscoresRepository;
    }

    M20::Games::HighscoresRepository& ApplicationsManager::GetHighscoresRepository()
    {
        _assert.IsNotNullptr(
            M30::Types::ETaskId::ApplicationsTask,
            _highscoresRepository, "_highscoresRepository");
        return *_highscoresRepository;
    }

    void ApplicationsManager::RequestHighscores(
        M20::Applications::EApplicationId applicationId)
    {
        GetHighscoresRepository().RequestLoad(applicationId);
    }

    M20::Games::EHighscoresStatus ApplicationsManager::GetHighscoresStatus(
        M20::Applications::EApplicationId applicationId) const
    {
        if (_highscoresRepository == nullptr)
        {
            return M20::Games::EHighscoresStatus::NotLoaded;
        }
        return _highscoresRepository->GetStatus(applicationId);
    }

    const M20::Games::Highscores& ApplicationsManager::GetHighscores(
        M20::Applications::EApplicationId applicationId) const
    {
        _assert.IsNotNullptr(
            M30::Types::ETaskId::ApplicationsTask,
            _highscoresRepository, "_highscoresRepository");
        return _highscoresRepository->Get(applicationId);
    }

    void ApplicationsManager::ResetHighscores(
        M20::Applications::EApplicationId applicationId)
    {
        GetHighscoresRepository().Reset(applicationId);
    }

    void ApplicationsManager::ResetSettings(
        M20::Applications::EApplicationId applicationId)
    {
        GetHighscoresRepository().ResetSettings(applicationId);
    }

    std::optional<uint32_t> ApplicationsManager::GetPendingHighscore() const
    {
        return (_activeApplication != nullptr)
            ? _activeApplication->GetPendingHighscore()
            : std::nullopt;
    }

    void ApplicationsManager::SubmitHighscore(
        M20::Applications::EApplicationId applicationId,
        std::string_view name,
        uint32_t score)
    {
        GetHighscoresRepository().Submit(applicationId, name, score);
    }

    const M20::Settings::Presets& ApplicationsManager::GetPresets(
        M20::Applications::EApplicationId applicationId) const
    {
        static const M20::Settings::Presets emptyPresets{};
        if (_highscoresRepository == nullptr)
        {
            return emptyPresets;
        }
        return _highscoresRepository->GetPresets(applicationId);
    }

    M20::Settings::Presets& ApplicationsManager::EditPresets(
        M20::Applications::EApplicationId applicationId)
    {
        return GetHighscoresRepository().EditPresets(applicationId);
    }

    void ApplicationsManager::StorePresets(
        M20::Applications::EApplicationId applicationId)
    {
        GetHighscoresRepository().Store(applicationId);
    }

    M27::MenuApplication& ApplicationsManager::GetMenuApplication()
    {
        return _menuApplication;
    }

    bool ApplicationsManager::IsMenuApplicationActive() const
    {
        return _activeApplication == &_menuApplication;
    }
} // namespace M20
