// @file ApplicationsTask.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M00_System/WatchDog.hpp"
#include "../M30_Messages/I2c/I2cInputQueue.hpp"
#include "../M30_Messages/Spi/SpiInputQueue.hpp"
#include <array>
#include <cstdint>
#include "ApplicationsManager.hpp"
#include "Games/HighscoresRepository.hpp"
#include "Nvs/NvsApplicationsInfo.hpp"
#include "Nvs/NvsSettings.hpp"
#include "Queues/I2cInputQueueReader.hpp"
#include "Queues/I2cOutputQueueWriter.hpp"
#include "Queues/LedStripsQueueWriter.hpp"
#include "Queues/PassiveBuzzerQueueWriter.hpp"
#include "Queues/SevenSegmentsDisplaysQueueWriter.hpp"

#include "../M81_RtosServices/RtosTask/RtosTask.hpp"
#include "../M90_Utilities/Task/Task.hpp"
#include "Queues/QueueWriters.hpp"
#include "Queues/SpiInputQueueReader.hpp"
#include "Queues/SpiOutputQueueWriter.hpp"

namespace M20
{
    class ApplicationsManager;
}

namespace M00
{
    class WatchDog;
}

namespace M27::Renderer
{
    class IStatesRenderer;
}

namespace M30::I2c
{
    class I2cOutputQueue;
}
namespace M30::LedStrips
{
    class LedStripsQueue;
}
namespace M30::PassiveBuzzer
{
    class PassiveBuzzerQueue;
}
namespace M30::SevenSegmentsDisplays
{
    class SevenSegmentsDisplaysQueue;
}
namespace M30::Spi
{
    class SpiInputQueue;
}
namespace M30::Spi
{
    class SpiOutputQueue;
}

namespace M80::NvsService
{
    class INvsService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M20
{
    class ApplicationsTask : public M90::Task::Task
    {
    public:
        static constexpr std::array<M00::WatchDog::TaskQueueInfo, 2u>
            TASK_QUEUES{{
                {
                    "I2CI",
                    static_cast<uint16_t>(
                        M30::I2c::I2cInputQueue::MESSAGE_QUEUE_LENGTH)
                },
                {
                    "SPII",
                    static_cast<uint16_t>(
                        M30::Spi::SpiInputQueue::MESSAGE_QUEUE_LENGTH)
                }
            }};

        ApplicationsTask(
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
            M90::Time::ITimeUtilities& timeUtilities);

        ApplicationsTask(
            const ApplicationsTask& ) = delete;

        ApplicationsTask& operator=(
            const ApplicationsTask& ) = delete;

        ApplicationsTask(
            ApplicationsTask &&) = delete;

        ApplicationsTask& operator=(
            ApplicationsTask &&) = delete;

        ~ApplicationsTask() override = default;

        void Initialize() override;

        void Run() override;

        static void TaskEntry(void *param);

    private:
        M90::Assert::IAssert& _assert;

        M00::WatchDog& _watchDog;

        M20::ApplicationsManager& _applicationsManager;

        M30::I2c::I2cInputQueue& _i2cInputQueue;

        M20::Queues::I2cInputQueueReader _i2cInputQueueReader;

        M30::I2c::I2cOutputQueue& _i2cOutputQueue;

        M20::Queues::I2cOutputQueueWriter _i2cOutputQueueWriter;

        M30::PassiveBuzzer::PassiveBuzzerQueue& _passiveBuzzerQueue;

        M20::Queues::PassiveBuzzerQueueWriter _passiveBuzzerQueueWriter;

        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue
           & _sevenSegmentsDisplaysQueue;

        M20::Queues::SevenSegmentsDisplaysQueueWriter
            _sevenSegmentsDisplaysQueueWriter;

        M30::Spi::SpiInputQueue& _spiInputQueue;

        M30::Spi::SpiOutputQueue& _spiOutputQueue;

        M20::Queues::SpiOutputQueueWriter _spiOutputQueueWriter;

        M20::Games::HighscoresRepository _highscoresRepository;

        M20::Queues::SpiInputQueueReader _spiInputQueueReader;

        M30::LedStrips::LedStripsQueue& _ledStripsQueue;

        M20::Queues::LedStripsQueueWriter _ledStripsQueueWriter;

        M20::Queues::QueueWriters _queueWriters;

        M20::Nvs::NvsSettings _nvsSettings;

        M20::Nvs::NvsApplicationsInfo _nvsApplicationsInfo;
    };
} // namespace M20
