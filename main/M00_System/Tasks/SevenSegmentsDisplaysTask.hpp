// @file SevenSegmentsDisplaysTask.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../WatchDog.hpp"
#include "../../M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../M40_DomainModels/SevenSegmentsDisplays/SevenSegmentsDisplaysQueueReader.hpp"
#include <array>
#include <cstdint>
#include "../../M60_DeviceDrivers/SevenSegmentsDisplays/SevenSegmentsDisplaysTaskDeviceDriversDelegate.hpp"
#include "../../M90_Utilities/Task/Task.hpp"

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M00
{
    class WatchDog;
}

namespace M00::Tasks
{
    class SevenSegmentsDisplaysTask : public M90::Task::Task
    {
    public:
        static constexpr std::array<M00::WatchDog::TaskQueueInfo, 1u>
            TASK_QUEUES{{
                {
                    "SEG",
                    static_cast<uint16_t>(
                        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::
                            MESSAGE_QUEUE_LENGTH)
                }
            }};

        SevenSegmentsDisplaysTask(
            M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader& 
                sevenSegmentsDisplaysQueueReader,
            M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate& 
                sevenSegmentsDisplaysTaskDeviceDriversDelegate,
            M00::WatchDog& watchDog,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        SevenSegmentsDisplaysTask(
            const SevenSegmentsDisplaysTask&) = delete;
    
        SevenSegmentsDisplaysTask& operator=(
            const SevenSegmentsDisplaysTask&) = delete;
    
        SevenSegmentsDisplaysTask(
            SevenSegmentsDisplaysTask&&) = delete;
    
        SevenSegmentsDisplaysTask& operator=(
            SevenSegmentsDisplaysTask&&) = delete;

        ~SevenSegmentsDisplaysTask() override = default;

        void Initialize() override;
    
        void Run() override;
    
        static void TaskEntry(
            void* param);

    private:
        M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader& 
            _sevenSegmentsDisplaysQueueReader;

        M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate&
            _sevenSegmentsDisplaysTaskDeviceDriversDelegate;

        M00::WatchDog& _watchDog;
    };
}
