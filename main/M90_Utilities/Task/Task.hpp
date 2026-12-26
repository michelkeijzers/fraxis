// @file Task.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M81_RtosServices/RtosTask/IRtosTask.hpp"

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::Task
{
    class Task
    {
    public:
        Task(
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        Task(
            const Task&) = delete;

        Task& operator=(
            const Task&) = delete;

        Task(
            Task&&) = delete;

        Task& operator=(
            Task&&) = delete;

        virtual ~Task() = default;

        void SetRtosTask(
            M81::RtosTask::IRtosTask& rtosTask);

        M81::RtosTask::IRtosTask& GetRtosTask();

        virtual void Initialize() = 0;

        virtual void Run() = 0;

    protected:
        M90::Assert::IAssert& GetAssert() const;

        M90::Log::ILog& GetLog() const;

    private:
        M81::RtosTask::IRtosTask* _rtosTask = nullptr;

        M90::Assert::IAssert& _assert;

        M90::Log::ILog& _log;
    };
}
