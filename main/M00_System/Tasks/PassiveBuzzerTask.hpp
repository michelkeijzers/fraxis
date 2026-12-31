// @file PassiveBuzzerTask.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once
#include "../WatchDog.hpp"
#include "../../M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerTaskDeviceDriversDelegate.hpp"
#include <array>
#include <cstdint>
#include "../../M90_Utilities/Task/Task.hpp"

namespace M40::PassiveBuzzer
{
    class PassiveBuzzerQueueReader;
}

namespace M60::Buzzer
{
    class PassiveBuzzerTaskDeviceDriversDelegate;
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

namespace M00
{
    class WatchDog;
}

namespace M00::Tasks
{
    class PassiveBuzzerTask : public M90::Task::Task
    {
    public:
        static constexpr std::array<M00::WatchDog::TaskQueueInfo, 1u>
            TASK_QUEUES{{
                {
                    "BUZ",
                    static_cast<uint16_t>(
                        M30::PassiveBuzzer::PassiveBuzzerQueue::
                            MESSAGE_QUEUE_LENGTH)
                }
            }};

        explicit PassiveBuzzerTask(
            M40::PassiveBuzzer::PassiveBuzzerQueueReader& passiveBuzzerQueueReader, 
            M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate&
                passiveBuzzerTaskDeviceDriversDelegate,
            M00::WatchDog& watchDog,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        PassiveBuzzerTask(
            const PassiveBuzzerTask&) = delete;
    
        PassiveBuzzerTask& operator=(
            const PassiveBuzzerTask&) = delete;
    
        PassiveBuzzerTask(
            PassiveBuzzerTask&&) = delete;
    
        PassiveBuzzerTask& operator=(
            PassiveBuzzerTask&&) = delete;

        ~PassiveBuzzerTask() override = default;

        void Initialize() override;
    
        void Run() override;
    
        static void TaskEntry(
            void* param);

    private:
        M40::PassiveBuzzer::PassiveBuzzerQueueReader& _passiveBuzzerQueueReader;

        M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate&
            _passiveBuzzerTaskDeviceDriversDelegate;

        M00::WatchDog& _watchDog;
    };
}
