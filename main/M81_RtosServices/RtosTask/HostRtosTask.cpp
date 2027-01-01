// @file HostRtosTask.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "HostRtosTask.hpp"
#include <chrono>
#include <thread>

namespace M81::RtosTask
{
    HostRtosTask::HostRtosTask(
        M90::Assert::IAssert& assert,
        TaskFunction_t func, // NOSONAR: TaskFunction_t expected
        void* param) // NOSONAR: ESP32 prefers void*
    :
        RtosTask(assert),
        _func(func),
        _param(param),
        _started(false)
    {
        // No functionality required.
    }

    HostRtosTask::~HostRtosTask()
    {
        if (_thread.joinable())
        {
            _thread.join();
        }
    }

    void HostRtosTask::Start()
    {
        if (_started)
        {
            return;
        }

        _started = true;
        _thread = std::thread([this]()
        {
            _func(_param);
        });
    }

    bool HostRtosTask::DelayTask(
        uint32_t ms)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
        return true;
    }

    uint32_t HostRtosTask::GetTaskTickCount()
    {
        using namespace std::chrono;
        return static_cast<uint32_t>(
            duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count());
    }

    uint32_t HostRtosTask::GetStackFreeBytes()
    {
        // The host simulator has no task stack to measure.
        return 0;
    }
}
