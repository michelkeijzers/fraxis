// @file ApplicationsTask.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Applications/ApplicationsInfo.hpp"
#include "Applications/IApplication.hpp"
#include "ApplicationsTask.hpp"
#include "../M00_System/WatchDog.hpp"
#include "../M30_Messages/I2c/I2cInputQueue.hpp"
#include "../M30_Messages/Spi/SpiInputQueue.hpp"
#include "ApplicationsManager.hpp"
#include "../M80_Services/RandomService/IRandomService.hpp"
#include "../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include "../M90_Utilities/Log/Log.hpp"
#include "../M90_Utilities/Math/MathUtilities.hpp"
#include <cstddef>
#include <cstring>

namespace M20
{
    using M20::Nvs::NvsApplicationsInfo;
    using M20::Nvs::NvsSettings;
    using M20::Queues::I2cInputQueueReader;
    using M20::Queues::I2cOutputQueueWriter;
    using M20::Queues::LedStripsQueueWriter;
    using M20::Queues::PassiveBuzzerQueueWriter;
    using M20::Queues::QueueWriters;
    using M20::Queues::SevenSegmentsDisplaysQueueWriter;
    using M20::Queues::SpiInputQueueReader;
    using M20::Queues::SpiOutputQueueWriter;

    ApplicationsTask::ApplicationsTask(
        M20::ApplicationsManager& applicationsManager,
        M30::I2c::I2cInputQueue& i2cInputQueue,
        M30::I2c::I2cOutputQueue& i2cOutputQueue,
        M30::LedStrips::LedStripsQueue& ledStripsQueue,
        M30::PassiveBuzzer::PassiveBuzzerQueue& passiveBuzzerQueue,
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue& sevenSegmentsDisplaysQueue,
        M30::Spi::SpiInputQueue& spiInputQueue,
        M30::Spi::SpiOutputQueue& spiOutputQueue,
        M80::NvsService::INvsService& nvsService,
        M00::WatchDog& watchDog,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities)
    : 
        Task(
            assert, 
            log), 
        _assert(assert),
        _watchDog(watchDog),
        _applicationsManager(applicationsManager),
        _i2cInputQueue(i2cInputQueue),
        _i2cInputQueueReader(
            assert, 
            log, 
            stringUtilities, 
            i2cInputQueue,
            _applicationsManager,
            timeUtilities),
        _i2cOutputQueue(i2cOutputQueue),
        _i2cOutputQueueWriter(
            assert, 
            log, 
            stringUtilities, 
            i2cOutputQueue),
        _passiveBuzzerQueue(
            passiveBuzzerQueue),
        _passiveBuzzerQueueWriter(
            assert, 
            log, 
            stringUtilities,
            passiveBuzzerQueue, 
            _applicationsManager),
        _sevenSegmentsDisplaysQueue(
            sevenSegmentsDisplaysQueue),
        _sevenSegmentsDisplaysQueueWriter(
            assert, 
            log, 
            stringUtilities,
            sevenSegmentsDisplaysQueue),
        _spiInputQueue(
            spiInputQueue),
        _spiOutputQueue(spiOutputQueue),
        _spiOutputQueueWriter(
            assert, 
            log, 
            stringUtilities, 
            spiOutputQueue),
        _highscoresRepository(_spiOutputQueueWriter),
        _spiInputQueueReader(
            assert,
            log,
            stringUtilities,
            spiInputQueue,
            _highscoresRepository),
        _ledStripsQueue(
            ledStripsQueue),
        _ledStripsQueueWriter(
            assert, 
            log, 
            stringUtilities,
            ledStripsQueue),
        _queueWriters(
            _i2cOutputQueueWriter, 
            _ledStripsQueueWriter,
            _passiveBuzzerQueueWriter,
            _sevenSegmentsDisplaysQueueWriter,
            _spiOutputQueueWriter),
        _nvsSettings(
            nvsService,
            assert,
            log,
            _i2cOutputQueueWriter, 
            _ledStripsQueueWriter,
            _sevenSegmentsDisplaysQueueWriter),
        _nvsApplicationsInfo(
            nvsService, 
            assert)
    {
        _applicationsManager.SetQueueWriters(_queueWriters); // TODO: HANDLE BETTER
        _applicationsManager.SetNvsApplicationsInfo(_nvsApplicationsInfo); // TODO: HANDLE BETTER
        _applicationsManager.SetHighscoresRepository(_highscoresRepository);
        M20::Applications::ApplicationsInfo::SetAssert(assert);
        M20::Applications::ApplicationsInfo::SetNvsApplicationsInfo(_nvsApplicationsInfo);
    }

    void ApplicationsTask::Initialize() 
    {
        _applicationsManager.Initialize();
    }

    void ApplicationsTask::Run()
    {
        M20::Applications::ApplicationsInfo::SetAssert(_assert);
        M20::Applications::ApplicationsInfo::SetNvsApplicationsInfo(
            _nvsApplicationsInfo);
        _nvsSettings.Read();
        _nvsApplicationsInfo.Read();

        using M20::Applications::Application;
        using M20::Applications::IApplication;
        using M27::States::ApplicationSelectionStates;

        M27::MenuApplication& menuApplication = _applicationsManager.GetMenuApplication();
        ApplicationSelectionStates& selectionStates =
            menuApplication.GetStates().GetApplicationSelectionStates();

        const uint8_t applicationTypeIndex =
            _nvsSettings.GetLastSelectedApplicationTypeIndex();
        selectionStates.SetSelectedApplicationType(
            (applicationTypeIndex < IApplication::NUMBER_OF_TYPES)
                ? static_cast<Application::EType>(applicationTypeIndex)
                : Application::EType::Game);

        selectionStates.FilterSelectableTags();
        const uint8_t tagIndex = _nvsSettings.GetLastSelectedTagIndex();
        const std::size_t selectableTagCount =
            selectionStates.GetSelectableTags().size();
        selectionStates.SetSelectedTagIndex(
            (static_cast<std::size_t>(tagIndex) < selectableTagCount)
                ? tagIndex
                : 0);

        const uint8_t viewModeIndex =
            _nvsSettings.GetLastSelectedViewModeIndex();
        selectionStates.SetSelectedViewMode(
            (viewModeIndex < ApplicationSelectionStates::NUMBER_OF_VIEW_MODES)
                ? static_cast<ApplicationSelectionStates::EViewMode>(
                    viewModeIndex)
                : ApplicationSelectionStates::EViewMode::All);

        selectionStates.FilterSelectableApplications();
        const uint16_t applicationIndex =
            _nvsSettings.GetLastSelectedApplicationIndex();
        const std::size_t selectableApplicationCount =
            selectionStates.GetSelectableApplicationIndices().size();
        selectionStates.SetSelectedApplicationIndex(
            (static_cast<std::size_t>(applicationIndex) <
                selectableApplicationCount)
                ? applicationIndex
                : 0);

        while (true)
        {
            while (_i2cInputQueueReader.HandleMessage())
            {
                // Handle all messages.
            }

            while (_spiInputQueueReader.HandleMessage())
            {
                // Handle all messages.
            }

            _i2cInputQueueReader.Update();
            _applicationsManager.Run();
            Application* activeApplication =
                _applicationsManager.GetActiveApplication();
            Application& currentApplication = (activeApplication != nullptr)
                ? *activeApplication
                : _applicationsManager.GetMenuApplication();
            const IApplication::EState currentState =
                currentApplication.GetState();
            const M30::Types::EApplicationState applicationState =
                (currentState == IApplication::EState::Running)
                    ? M30::Types::EApplicationState::Running
                    : ((currentState == IApplication::EState::Paused)
                        ? M30::Types::EApplicationState::Paused
                        : M30::Types::EApplicationState::Idle);
            _watchDog.SendApplicationData(
                M20::Applications::ApplicationsInfo::GetNameById(
                    currentApplication.GetApplicationId()),
                applicationState);
            _watchDog.SendHeartBeat(M30::Types::ETaskId::ApplicationsTask);
            _watchDog.SendStackData(
                M30::Types::ETaskId::ApplicationsTask,
                GetRtosTask().GetStackFreeBytes());
            const M00::WatchDog::QueueData queues[] =
            {
                M00::WatchDog::MakeQueueData(
                    "I2CI",
                    _i2cInputQueueReader.GetQueue(),
                    static_cast<uint16_t>(
                        M30::I2c::I2cInputQueue::MESSAGE_QUEUE_LENGTH)),
                M00::WatchDog::MakeQueueData(
                    "SPII",
                    _spiInputQueueReader.GetQueue(),
                    static_cast<uint16_t>(
                        M30::Spi::SpiInputQueue::MESSAGE_QUEUE_LENGTH))
            };
            _watchDog.SendQueueData(M30::Types::ETaskId::ApplicationsTask, queues);
            GetRtosTask().DelayTask(1);
        }
        GetLog().Exit(M30::Types::ETaskId::ApplicationsTask,
                      "ApplicationsTask::Run");
    }

    /* static */ void
    ApplicationsTask::TaskEntry(void *param) // NOSONAR: ESP32 expects void*
    {
        auto& self = *static_cast<ApplicationsTask *>(param);
        self.Run();
    }
} // namespace M20
