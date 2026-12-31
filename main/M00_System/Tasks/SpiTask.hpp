// @file SpiTask.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../WatchDog.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M40_DomainModels/Spi/SpiOutputQueueReader.hpp"
#include <array>
#include <cstdint>
#include "../../M60_DeviceDrivers/Spi/SpiTaskDeviceDriversDelegate.hpp"
#include "../../M90_Utilities/Task/Task.hpp"

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class Ilog;
}

class RtosTask;
class MicroSdCard;
namespace M30::Spi { class SpiOutputQueue; }
class SpiInputQueueWriter;

namespace M00
{
    class WatchDog;
}

namespace M00::Tasks
{
    class SpiTask : public M90::Task::Task
    {
    public:
        static constexpr std::array<M00::WatchDog::TaskQueueInfo, 1u>
            TASK_QUEUES{{
                {
                    "SPIO",
                    static_cast<uint16_t>(
                        M30::Spi::SpiOutputQueue::MESSAGE_QUEUE_LENGTH)
                }
            }};

        explicit SpiTask(
            M40::SpiService::SpiOutputQueueReader& spiOutputQueueReader,
            M60::SpiService::SpiTaskDeviceDriversDelegate& spiTaskDeviceDriversDelegate,
            M00::WatchDog& watchDog,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        SpiTask(
            const SpiTask&) = delete;
    
        SpiTask& operator=(
            const SpiTask&) = delete;
    
        SpiTask(
            SpiTask&&) = delete;
    
        SpiTask& operator=(
            SpiTask&&) = delete;

        ~SpiTask() override = default;

        void Initialize() override;
    
        void Run() override;
    
        static void TaskEntry(
            void* param);

    private:
        M40::SpiService::SpiOutputQueueReader& _spiOutputQueueReader;

        M60::SpiService::SpiTaskDeviceDriversDelegate& _spiTaskDeviceDriversDelegate;

        M00::WatchDog& _watchDog;
    };
}
