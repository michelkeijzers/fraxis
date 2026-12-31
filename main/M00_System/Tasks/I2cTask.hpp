// @file I2cTask.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../WatchDog.hpp"
#include "../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../M40_DomainModels/I2c/I2cOutputQueueReader.hpp"
#include <array>
#include <cstdint>
#include "../../M60_DeviceDrivers/I2c/I2cTaskDeviceDriversDelegate.hpp"
#include "../../M90_Utilities/Task/Task.hpp"

namespace M40::I2c
{
    class I2cOutputQueueReader;
    class IoPinsDomainModel;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M60::I2c
{
    class Lcd2004DeviceDriver;
    class Mcp23017DeviceDriver;
    class I2cTaskDeviceDriversDelegate;
}

namespace M30::I2c { class I2cOutputQueue; }

namespace M50::I2c
{
    class Mcp23017DeviceModel;
}

class RtosTask;
class Lcd2004;

namespace M00
{
    class WatchDog;
}

namespace M00::Tasks
{
    class I2cTask : public M90::Task::Task
    {
    public:
        static constexpr std::array<M00::WatchDog::TaskQueueInfo, 1u>
            TASK_QUEUES{{
                {
                    "I2CO",
                    static_cast<uint16_t>(
                        M30::I2c::I2cOutputQueue::MESSAGE_QUEUE_LENGTH)
                }
            }};

        explicit I2cTask(
            M40::I2c::I2cOutputQueueReader& i2cOutputQueueReader,
            M60::I2c::I2cTaskDeviceDriversDelegate& i2cTaskDeviceDriversDelegate,
            M00::WatchDog& watchDog,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        I2cTask(
            const I2cTask&) = delete;
    
        I2cTask& operator=(
            const I2cTask&) = delete;
    
        I2cTask(
            I2cTask&&) = delete;
    
        I2cTask& operator=(
            I2cTask&&) = delete;

        ~I2cTask() override = default;

        void Initialize() override;
    
        void Run() override;
    
        static void TaskEntry(
            void* param);

    private:
        M40::I2c::I2cOutputQueueReader& _i2cOutputQueueReader;

        M60::I2c::I2cTaskDeviceDriversDelegate& _i2cTaskDeviceDriversDelegate;

        M00::WatchDog& _watchDog;
    };
}
