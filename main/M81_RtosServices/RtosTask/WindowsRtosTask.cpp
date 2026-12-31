// @file WindowsRtosTask.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "WindowsRtosTask.hpp"
#include "../RtosQueue/WindowsRtosQueue.hpp"
#include "../RtosService/WindowsRtosService.hpp"
#include "../../M90_Utilities/Log/Log.hpp"
#include "Windows.h"
#include <chrono>
#include <thread>

namespace M81::RtosTask
{
    WindowsRtosTask::WindowsRtosTask(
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

    void WindowsRtosTask::Start()
    {
        if (_started)
        {
            return;
        }

        _started = true;
        _thread = std::jthread([this]() {
            _func(_param);
            });
    }

    bool WindowsRtosTask::DelayTask(
        uint32_t ms)
    {
        HANDLE timer = CreateWaitableTimer(nullptr, TRUE, nullptr);
        LARGE_INTEGER li;
        li.QuadPart = -static_cast<LONGLONG>(ms) * 10000LL;  // 100ns units, negative = relative

        SetWaitableTimer(timer,& li, 0, nullptr, nullptr, FALSE);
        WaitForSingleObject(timer, ms * 1000);
        CloseHandle(timer);

        return true;
    }

    void WindowsRtosTask::PreciseSleep(double milliseconds) const
    {
        auto start = std::chrono::high_resolution_clock::now();
        auto end = start + std::chrono::duration<double, std::milli>(milliseconds);

        // Hybrid approach: Sleep for most of the time, then busy-wait
        if (milliseconds > 2.0)
        {
            std::this_thread::sleep_for(
                std::chrono::milliseconds(static_cast<long long>(milliseconds - 1)));
        }

        // Busy-wait for the remainder
        while (std::chrono::high_resolution_clock::now() < end)
        {
            // Spin
        }
    }

    uint32_t WindowsRtosTask::GetTaskTickCount()
    {
        using namespace std::chrono;
        return (uint32_t)duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
    }

    uint32_t WindowsRtosTask::GetStackFreeBytes()
    {
        // The Windows simulator has no task stack to measure.
        return 0;
    }
}
