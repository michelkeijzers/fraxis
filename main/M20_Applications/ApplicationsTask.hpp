#pragma once

#include "ApplicationsManager.hpp"
#include "Nvs/NvsSettings.hpp"
#include "Nvs/NvsApplicationsInfo.hpp"
#include "Queues/I2cInputQueueReader.hpp"
#include "Queues/I2cOutputQueueWriter.hpp"
#include "Queues/LedStripsQueueWriter.hpp"
#include "Queues/PassiveBuzzerQueueWriter.hpp"
#include "Queues/SevenSegmentsDisplaysQueueWriter.hpp"

#include "Queues/SpiInputQueueReader.hpp"
#include "Queues/SpiOutputQueueWriter.hpp"
#include "Queues/QueueWriters.hpp"
#include "../M81_RtosServices/RtosTask/RtosTask.hpp"
#include "../M90_Utilities/Task/Task.hpp"

class ApplicationsManager;
namespace M30::I2c { class I2cInputQueue; }
namespace M30::I2c { class I2cOutputQueue; }
namespace M30::LedStrips { class LedStripsQueue; }
namespace M30::PassiveBuzzer { class PassiveBuzzerQueue; }
namespace M30::SevenSegmentsDisplays { class SevenSegmentsDisplaysQueue; }
namespace M30::Spi { class SpiInputQueue; }
namespace M30::Spi { class SpiOutputQueue; }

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

class ApplicationsTask : public M90::Task::Task
{
public:
    ApplicationsTask(
        M30::I2c::I2cInputQueue& i2cInputQueue,
        M30::I2c::I2cOutputQueue& i2cOutputQueue,
        M30::LedStrips::LedStripsQueue& ledStripsQueue,
        M30::PassiveBuzzer::PassiveBuzzerQueue& passiveBuzzerQueue,
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue& sevenSegmentsDisplaysQueue,
        M30::Spi::SpiInputQueue& spiInputQueue,
        M30::Spi::SpiOutputQueue& spiOutputQueue,
        M80::NvsService::INvsService& nvsService,
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::Log::ILog& log,
        M90::Math::IMathUtilities& mathUtilities,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities);

    ApplicationsTask(
        const ApplicationsTask&) = delete;
    
    ApplicationsTask& operator=(
        const ApplicationsTask&) = delete;
    
    ApplicationsTask(
        ApplicationsTask&&) = delete;
    
    ApplicationsTask& operator=(
        ApplicationsTask&&) = delete;

    ~ApplicationsTask() override= default;

    void Initialize() override;
    
    void Run() override;
    
    static void TaskEntry(
        void* param);

private:
    M90::Assert::IAssert& _assert;

    ApplicationsManager _applicationsManager;

    M30::I2c::I2cInputQueue& _i2cInputQueue;
    
    I2cInputQueueReader _i2cInputQueueReader;

    M30::I2c::I2cOutputQueue& _i2cOutputQueue;
    
    I2cOutputQueueWriter _i2cOutputQueueWriter;

    M30::PassiveBuzzer::PassiveBuzzerQueue& _passiveBuzzerQueue;

    PassiveBuzzerQueueWriter _passiveBuzzerQueueWriter;

    M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue& _sevenSegmentsDisplaysQueue;

    SevenSegmentsDisplaysQueueWriter _sevenSegmentsDisplaysQueueWriter;

    M30::Spi::SpiInputQueue& _spiInputQueue;
    
    SpiInputQueueReader _spiInputQueueReader;

    M30::Spi::SpiOutputQueue& _spiOutputQueue;
    
    SpiOutputQueueWriter _spiOutputQueueWriter;

    M30::LedStrips::LedStripsQueue& _ledStripsQueue;
    
    LedStripsQueueWriter _ledStripsQueueWriter;

    QueueWriters _queueWriters;

    NvsSettings _nvsSettings;
    
    NvsApplicationsInfo _nvsApplicationsInfo;
};
