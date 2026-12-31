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
#include "Applications/Send.hpp"
#include "ApplicationsFactory.hpp"
#include "ApplicationsTask.hpp"
#include "Queues/QueueWriters.hpp"
#include <cstdint>

namespace M20
{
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
        _ioStates(),
        _activeApplication(nullptr), 
        _menuApplication(menuApplication),
        _randomService(randomService), 
        _assert(assert),
        _stringUtilities(stringUtilities), 
        _isPaused(false),
        _destroyFunction(nullptr)
    {
        //  No actions required.
    }

    void ApplicationsManager::Initialize()
    {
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
            applicationId, _send, _applicationArena, _randomService, _assert, _stringUtilities);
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
        }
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
        _activeApplication = &application;
        _activeApplication->GetSend().SetQueueWriters(*_queueWriters);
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
        }
    }

    void ApplicationsManager::ResumeApplication()
    {
        _isPaused = false;
        if (_activeApplication)
        {
            _activeApplication->Resume();
        }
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
        }

        if (_activeApplication)
        {
            _activeApplication->Start();
        }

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

    void ApplicationsManager::SyncNvsSettings()
    {
        _nvsSettings.Sync();
    }

    M20::Nvs::NvsSettings& ApplicationsManager::GetNvsSettings()
    {
        return _nvsSettings;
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

    M27::MenuApplication& ApplicationsManager::GetMenuApplication()
    {
        return _menuApplication;
    }

    bool ApplicationsManager::IsMenuApplicationActive() const
    {
        return _activeApplication == &_menuApplication;
    }
} // namespace M20
