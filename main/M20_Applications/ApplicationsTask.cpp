// @file ApplicationsTask.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ApplicationsTask.hpp"
#include "../M80_Services/RandomService/IRandomService.hpp"
#include "../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include "../M90_Utilities/Log/Log.hpp"
#include "../M90_Utilities/Math/MathUtilities.hpp"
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
        M30::I2c::I2cInputQueue& i2cInputQueue,
        M30::I2c::I2cOutputQueue& i2cOutputQueue,
        M30::LedStrips::LedStripsQueue& ledStripsQueue,
        M30::PassiveBuzzer::PassiveBuzzerQueue& passiveBuzzerQueue,
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue
           & sevenSegmentsDisplaysQueue,
        M30::Spi::SpiInputQueue& spiInputQueue,
        M30::Spi::SpiOutputQueue& spiOutputQueue,
        M80::NvsService::INvsService& nvsService,
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::Log::ILog& log, M90::Math::IMathUtilities& mathUtilities,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities)
        : Task(assert, log), _assert(assert),
          _applicationsManager(randomService, assert, containerUtilities,
                               mathUtilities, stringUtilities, timeUtilities),
          _i2cInputQueue(i2cInputQueue),
          _i2cInputQueueReader(assert, log, stringUtilities, i2cInputQueue,
                               _applicationsManager),
          _i2cOutputQueue(i2cOutputQueue),
          _i2cOutputQueueWriter(assert, log, stringUtilities, i2cOutputQueue,
                                _applicationsManager),
          _passiveBuzzerQueue(passiveBuzzerQueue),
          _passiveBuzzerQueueWriter(assert, log, stringUtilities,
                                    passiveBuzzerQueue, _applicationsManager),
          _sevenSegmentsDisplaysQueue(sevenSegmentsDisplaysQueue),
          _sevenSegmentsDisplaysQueueWriter(assert, log, stringUtilities,
                                            sevenSegmentsDisplaysQueue,
                                            _applicationsManager),
          _spiInputQueue(spiInputQueue),
          _spiInputQueueReader(assert, log, stringUtilities, spiInputQueue,
                               _applicationsManager),
          _spiOutputQueue(spiOutputQueue),
          _spiOutputQueueWriter(assert, log, stringUtilities, spiOutputQueue,
                                _applicationsManager),
          _ledStripsQueue(ledStripsQueue),
          _ledStripsQueueWriter(assert, log, stringUtilities, ledStripsQueue,
                                _applicationsManager),
          _queueWriters(_i2cOutputQueueWriter, _ledStripsQueueWriter,
                        _passiveBuzzerQueueWriter,
                        _sevenSegmentsDisplaysQueueWriter,
                        _spiOutputQueueWriter),
          _nvsSettings(nvsService, assert, log, _applicationsManager,
                       _i2cOutputQueueWriter, _ledStripsQueueWriter,
                       _sevenSegmentsDisplaysQueueWriter),
          _nvsApplicationsInfo(nvsService, assert)
    {
        _applicationsManager.SetQueueWriters(_queueWriters);
        _applicationsManager.SetNvsSettings(_nvsSettings);
        _applicationsManager.SetNvsApplicationsInfo(_nvsApplicationsInfo);
    }

    void ApplicationsTask::Initialize() { _applicationsManager.Initialize(); }

    void ApplicationsTask::Run()
    {
        _nvsSettings.Read();
        _nvsApplicationsInfo.Read();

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

            _applicationsManager.Run();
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
