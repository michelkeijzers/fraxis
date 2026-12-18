// @file DiagnosticsTask.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../WatchDog.hpp"
#include "../DiagnosticsManager.hpp"
#include "../Queues/DiagnosticsQueueReader.hpp"
#include "../../M90_Utilities/Task/Task.hpp"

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
}

class RtosTask;

namespace M00::Tasks
{
    class DiagnosticsTask : public M90::Task::Task
    {
    public:
        explicit DiagnosticsTask(
            M00::WatchDog& watchDog,
            M00::Queues::DiagnosticsQueueReader& diagnosticsQueueReader,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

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
        M00::Queues::DiagnosticsQueueReader& _diagnosticsQueueReader;

        M00::WatchDog& _watchDog;
    };
}
