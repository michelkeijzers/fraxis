// @file ApplicationsManager.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only


#include "ApplicationsManager.hpp"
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
    using M20::Applications::Application;
    using M20::Applications::EApplicationId;
    using M20::Applications::Send;
    using M20::Nvs::NvsApplicationsInfo;
    using M20::Nvs::NvsSettings;
    using M20::Queues::QueueWriters;

    ApplicationsManager::ApplicationsManager(
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::Math::IMathUtilities& mathUtilities,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities)
        : _randomService(randomService), _assert(assert),
          _stringUtilities(stringUtilities), _send(assert),
          _queueWriters(nullptr), _nvsSettings(nullptr),
          _nvsApplicationsInfo(nullptr), _ioStates(),
          _menuApplication(randomService, assert, containerUtilities,
                           mathUtilities, stringUtilities, timeUtilities,
                           *this),
          _applicationArena(), _activeApplication(nullptr), _isPaused(false),
          _destroyFunction(nullptr)
    {
        //  No actions required.
    }

    void ApplicationsManager::Initialize()
    {
        _send.SetQueueWriters(GetQueueWriters());
        _menuApplication.Start();
    }

    Send& ApplicationsManager::GetSend() { return _send; }

    QueueWriters& ApplicationsManager::GetQueueWriters()
    {
        return *_queueWriters;
    }

    ApplicationsFactory::Result
    ApplicationsManager::CreateApplication(EApplicationId applicationId)
    {
        return ApplicationsFactory::Create(applicationId, _applicationArena,
                                           _randomService, _assert,
                                           _stringUtilities, *this);
    }

    void ApplicationsManager::SetQueueWriters(QueueWriters& queueWriters)
    {
        _queueWriters =& queueWriters;
    }

    void ApplicationsManager::SetNvsSettings(NvsSettings& nvsSettings)
    {
        _nvsSettings =& nvsSettings;
    }

    void ApplicationsManager::OnJoystickDirectionChanged(
        M30::Types::EJoystickId id, M30::Types::EJoystickDirection direction)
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
    ApplicationsManager::OnJoystickButtonChanged(M30::Types::EJoystickId id,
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
    void ApplicationsManager::OnSystemButtonChanged(bool state)
    {
        _ioStates.GetSystemButtonState().SetState(state);
        _menuApplication.OnSystemButtonChanged(state);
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

    Application *ApplicationsManager::GetActiveApplication()
    {
        return _activeApplication;
    }

    void ApplicationsManager::SetActiveApplication(Application& application)
    {
        _activeApplication =& application;
        _activeApplication->GetSend().SetQueueWriters(*_queueWriters);
    }

    bool ApplicationsManager::IsPaused() const { return _isPaused; }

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
        _activeApplication->Resume();
    }

    void ApplicationsManager::StartApplication(EApplicationId applicationId)
    {
        if (applicationId != EApplicationId::Menu)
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

    void ApplicationsManager::StopApplication(EApplicationId applicationId)
    {
        if ((applicationId != EApplicationId::Menu) && _activeApplication)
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

        StartApplication(EApplicationId::Menu);

        DisableTm1637Displays();
        ResetLeds();
        ClearLedStrips();
    }

    /// @brief Disabled TM1637 displays. Always called by menu application.
    void ApplicationsManager::DisableTm1637Displays()
    {
        Send& send = _menuApplication.GetSend();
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
        Send& send = _menuApplication.GetSend();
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
        Send& send = _menuApplication.GetSend();
        for (uint8_t x = 0;
             x <
             M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LEDS_PER_LED_STRIP;
             x++)
        {
            for (uint8_t y = 0;
                 y < M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LED_STRIPS;
                 y++)
            {
                send.Pixel(x, y, 0, 0, 0);
            }
        }
    }

    NvsSettings& ApplicationsManager::GetNvsSettings()
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _nvsSettings, "_nvsSettings");
        return *_nvsSettings;
    }

    void ApplicationsManager::SyncNvsSettings()
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _nvsSettings, "_nvsSettings");
        _nvsSettings->Sync();
    }

    NvsApplicationsInfo& ApplicationsManager::GetNvsApplicationsInfo()
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _nvsApplicationsInfo, "_nvsApplicationsInfo");
        return *_nvsApplicationsInfo;
    }

    void ApplicationsManager::SyncNvsApplicationsInfo()
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _nvsApplicationsInfo, "_nvsApplicationsInfo");
        _nvsApplicationsInfo->Sync();
    }

    void ApplicationsManager::SetNvsApplicationsInfo(
        NvsApplicationsInfo& nvsApplicationsInfo)
    {
        _nvsApplicationsInfo =& nvsApplicationsInfo;
    }

    M27::MenuApplication *ApplicationsManager::GetMenuApplication()
    {
        return& _menuApplication;
    }

    bool ApplicationsManager::IsMenuApplicationActive() const
    {
        return _activeApplication ==& _menuApplication;
    }
} // namespace M20
