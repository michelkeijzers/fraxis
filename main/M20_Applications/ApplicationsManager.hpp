// @file ApplicationsManager.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M27_Menu/MenuApplication.hpp"
#include "../M30_Messages/Types.hpp"
#include "../M40_DomainModels/I2c/IoPins/IJoystick.hpp"
#include "ApplicationArena.hpp"
#include "Applications/Application.hpp"
#include "Applications/ApplicationIds.hpp"
#include "Applications/ApplicationsInfo.hpp"
#include "ApplicationsFactory.hpp"
#include "IEventListener.hpp"
#include <cstdint>
#include <memory>
#include <vector>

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

namespace M20
{
    class ApplicationsTask;

    class ApplicationsManager : public IEventListener
    {
    public:
        struct ApplicationInfo
        {
            M20::Applications::EApplicationId id;
            const char *name;
        };

        ApplicationsManager(
            M80::RandomService::IRandomService& randomService,
            M90::Assert::IAssert& assert,
            M90::Container::IContainerUtilities& containerUtilities,
            M90::Math::IMathUtilities& mathUtilities,
            M90::String::IStringUtilities& stringUtilities,
            M90::Time::ITimeUtilities& timeUtilities);

        ApplicationsManager(const ApplicationsManager& ) = delete;

        ApplicationsManager& operator=(const ApplicationsManager& ) = delete;

        ApplicationsManager(ApplicationsManager &&) = delete;

        ApplicationsManager& operator=(ApplicationsManager &&) = delete;

        ~ApplicationsManager() override = default;

        void Initialize();

        ApplicationsFactory::Result
        CreateApplication(M20::Applications::EApplicationId applicationId);

        [[nodiscard]] M20::Applications::Send& GetSend();

        M20::Queues::QueueWriters& GetQueueWriters();
        void SetQueueWriters(M20::Queues::QueueWriters& queueWriters);

        void SetNvsSettings(M20::Nvs::NvsSettings& nvsSettings);

        void SetNvsApplicationsInfo(
            M20::Nvs::NvsApplicationsInfo& nvsApplicationsInfo);

        void OnJoystickDirectionChanged(
            M30::Types::EJoystickId joystickId,
            M30::Types::EJoystickDirection direction) override;

        void OnJoystickButtonChanged(M30::Types::EJoystickId joystickId,
                                     bool state) override;

        void OnSystemButtonChanged(bool state) override;

        void Run();

        M20::IoStates::IoStates& GetIoStates();

        M20::Applications::Application *GetActiveApplication();
        void SetActiveApplication(M20::Applications::Application& application);

        [[nodiscard]] bool IsPaused() const;

        void StartApplication(M20::Applications::EApplicationId applicationId);

        void PauseApplication();

        void ResumeApplication();

        void StopApplication(M20::Applications::EApplicationId applicationId);

        M20::Nvs::NvsSettings& GetNvsSettings();

        void SyncNvsSettings();

        M20::Nvs::NvsApplicationsInfo& GetNvsApplicationsInfo();

        void SyncNvsApplicationsInfo();

        M27::MenuApplication *GetMenuApplication();

        [[nodiscard]] bool IsMenuApplicationActive() const;

    private:
        M80::RandomService::IRandomService& _randomService;

        M90::Assert::IAssert& _assert;

        M90::String::IStringUtilities& _stringUtilities;

        M20::Applications::Send _send;

        M20::Queues::QueueWriters *_queueWriters = nullptr;

        M20::Nvs::NvsSettings *_nvsSettings = nullptr;

        M20::Nvs::NvsApplicationsInfo *_nvsApplicationsInfo = nullptr;

        M20::IoStates::IoStates _ioStates;

        M27::MenuApplication _menuApplication;

        ApplicationArena _applicationArena;

        M20::Applications::Application *_activeApplication = nullptr;

        bool _isPaused;

        void (*_destroyFunction)(M20::Applications::Application *);

        void DisableTm1637Displays();

        void ResetLeds();

        void ClearLedStrips();
    };
} // namespace M20
