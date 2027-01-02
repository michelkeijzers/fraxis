// @file DiagnosticsTask.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../WatchDog.hpp"
#include "../DiagnosticsManager.hpp"
#include "../Queues/DiagnosticsQueueReader.hpp"
#include "../../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../M90_Utilities/Task/Task.hpp"
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M00::Queues
{
class DiagnosticsQueueReader;
class DiagnosticsQueueWriter;
}

namespace M81::RtosService
{
    class IRtosService;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M80::UartService
{
    class IUartService;
}

namespace M80::NvsService
{
class INvsService;
}

class RtosTask;

namespace M00::Tasks
{
    class DiagnosticsTask : public M90::Task::Task
    {
    public:
        const static std::chrono::microseconds MEMORY_DATA_INTERVAL_US;

        static constexpr std::array<M00::WatchDog::TaskQueueInfo, 1u>
            TASK_QUEUES{{
                {
                    "DIAG",
                    static_cast<uint16_t>(
                        M30::Diagnostics::DiagnosticsQueue::
                            MESSAGE_QUEUE_LENGTH)
                }
            }};

        explicit DiagnosticsTask(
            M00::WatchDog &watchDog,
            M00::Queues::DiagnosticsQueueReader &diagnosticsQueueReader,
            M00::Queues::DiagnosticsQueueWriter &diagnosticsQueueWriter,
            M81::RtosService::IRtosService &rtosService,
            M90::Time::ITimeUtilities &timeUtilities,
            M80::UartService::IUartService &uartService,
            M90::Assert::IAssert &assert, M90::Log::ILog &log,
            M80::NvsService::INvsService *nvsService = nullptr);

        DiagnosticsTask(
            const DiagnosticsTask&) = delete;

        DiagnosticsTask& operator=(
            const DiagnosticsTask&) = delete;

        DiagnosticsTask(
            DiagnosticsTask&&) = delete;

        DiagnosticsTask& operator=(
            DiagnosticsTask&&) = delete;

        ~DiagnosticsTask() override = default;

        void Initialize() override;
    
        void Run() override;
    
        static void TaskEntry(
            void* param);

    private:
        static constexpr std::size_t INFO_REQUEST_MAX_LENGTH = 8u;

        void DrainQueue();

        void SendBootInfo();

        void SendInfoFacts();

        void SendNvsInfo();

        void PollInfoRequest();

        void SendMemoryData();

        M00::Queues::DiagnosticsQueueReader& _diagnosticsQueueReader;

        M00::Queues::DiagnosticsQueueWriter& _diagnosticsQueueWriter;

        M00::WatchDog& _watchDog;

        M81::RtosService::IRtosService& _rtosService;

        M90::Time::ITimeUtilities& _timeUtilities;

        M80::UartService::IUartService& _uartService;

        std::chrono::microseconds _lastMemoryDataTimeStamp;

        std::array<char, INFO_REQUEST_MAX_LENGTH> _infoRequestBuffer{};

        std::size_t _infoRequestLength = 0u;

        bool _infoRequestOverflow = false;

        M80::NvsService::INvsService *_nvsService;
    };
}
