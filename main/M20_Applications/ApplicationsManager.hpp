#pragma once

#include "ApplicationArena.hpp"
#include "ApplicationsFactory.hpp"
#include "IEventListener.hpp"
#include "Applications/ApplicationIds.hpp"
#include "Applications/Application.hpp"
#include "Applications/ApplicationsInfo.hpp"
#include "../M27_Menu/MenuApplication.hpp"
#include "../M30_Messages/Types.hpp"
#include "../M40_DomainModels/I2c/IoPins/IJoystick.hpp"
#include <vector>
#include <memory>
#include <cstdint>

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

class ApplicationArena;
class Application;
class ApplicationsInfo;
class ApplicationsTask;
class QueueWriters;
class NvsSettings;
class NvsApplicationsInfo;

class ApplicationsManager : public IEventListener
{
public:
    struct ApplicationInfo
    {
        EApplicationId id;
        const char* name; // NOSONAR TODO: Store in firmware, same for application type
    };

    ApplicationsManager(
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::Math::IMathUtilities& mathUtilities,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities);

    ApplicationsManager(
        const ApplicationsManager&) = delete;
    
    ApplicationsManager& operator=(
        const ApplicationsManager&) = delete;
    
    ApplicationsManager(
        ApplicationsManager&&) = delete;
    
    ApplicationsManager& operator=(
        ApplicationsManager&&) = delete;

    ~ApplicationsManager() override = default;
    
    void Initialize();

    ApplicationsFactory::Result CreateApplication(
        EApplicationId applicationId);

    [[nodiscard]] Send& GetSend();

    QueueWriters& GetQueueWriters();
    void SetQueueWriters(
        QueueWriters& queueWriters);
    
    void SetNvsSettings(
        NvsSettings& nvsSettings);

    void SetNvsApplicationsInfo(
        NvsApplicationsInfo& nvsApplicationsInfo);

    void OnJoystickDirectionChanged(
        M30::Types::EJoystickId joystickId, 
        M30::Types::EJoystickDirection direction) override;

    void OnJoystickButtonChanged(
        M30::Types::EJoystickId joystickId, 
        bool state) override;

    void OnSystemButtonChanged(
        bool state) override;
    
    void Run();

    IoStates& GetIoStates();

    Application* GetActiveApplication();
    void SetActiveApplication(
        Application& application);

    [[nodiscard]] bool IsPaused() const;

    void StartApplication(
        EApplicationId applicationId);

    void PauseApplication();

    void ResumeApplication();

    void StopApplication(
        EApplicationId applicationId);

    NvsSettings& GetNvsSettings();

    void SyncNvsSettings();

    NvsApplicationsInfo& GetNvsApplicationsInfo();

    void SyncNvsApplicationsInfo();

    MenuApplication* GetMenuApplication();
    
    [[nodiscard]] bool IsMenuApplicationActive() const;

private:
    M80::RandomService::IRandomService& _randomService;

    M90::Assert::IAssert& _assert;

    M90::String::IStringUtilities& _stringUtilities;

    Send _send;
    
    QueueWriters* _queueWriters = nullptr;
    
    NvsSettings* _nvsSettings = nullptr;
    
    NvsApplicationsInfo* _nvsApplicationsInfo = nullptr;
    
    IoStates _ioStates;
    
    MenuApplication _menuApplication;
    
    ApplicationArena _applicationArena;
    
    Application* _activeApplication = nullptr;
    
    bool _isPaused;

    void (*_destroyFunction)(Application*);

    void DisableTm1637Displays();
    
    void ResetLeds();
    
    void ClearLedStrips();
};
