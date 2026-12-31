// @file WindowsRtosTask.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "RtosTask.hpp"
#include <cstdint>
#include <thread>

namespace M90::Assert
{
    class IAssert;
}

namespace M81::RtosTask
{
    class WindowsRtosTask : public RtosTask
    {
    public:
        WindowsRtosTask(
            M90::Assert::IAssert& assert,
            TaskFunction_t func,
            void* param);

        ~WindowsRtosTask() = default;

        void Start() override;

        bool DelayTask(
            uint32_t ms) override;

        uint32_t GetTaskTickCount() override;

        uint32_t GetStackFreeBytes() override;

    private:
        void PreciseSleep(double milliseconds) const;

        TaskFunction_t _func;

        void* _param; // NOSONAR: ESP32 prefers void*

        std::jthread _thread;

        bool _started;
    };
}
