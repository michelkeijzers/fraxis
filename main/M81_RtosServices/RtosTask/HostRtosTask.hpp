// @file HostRtosTask.hpp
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
    /// @brief Standard C++ task for the host simulators.
    /// @details Runs the task function on a std::thread and uses the standard
    /// thread sleep for delays.
    class HostRtosTask : public RtosTask
    {
    public:
        HostRtosTask(
            M90::Assert::IAssert& assert,
            TaskFunction_t func,
            void* param);

        ~HostRtosTask();

        void Start() override;

        bool DelayTask(
            uint32_t ms) override;

        uint32_t GetTaskTickCount() override;

        uint32_t GetStackFreeBytes() override;

    private:
        TaskFunction_t _func;

        void* _param; // NOSONAR: ESP32 prefers void*

        std::thread _thread;

        bool _started;
    };
}
