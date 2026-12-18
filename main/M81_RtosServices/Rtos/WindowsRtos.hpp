// @file WindowsRtos.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Rtos.hpp"
#include <cstdint>
#include <memory>

namespace M81
{
    namespace RtosQueue
    {
        class RtosQueue;
    }

    namespace RtosTask
    {
        class RtosTask;
    }
}

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4250)
#endif

namespace M81::Rtos
{
    class WindowsRtos : public Rtos
    {
    public:
        explicit WindowsRtos(
            M90::Assert::IAssert& assert);

        WindowsRtos& operator=(
            const WindowsRtos&) = delete;

        WindowsRtos(
            WindowsRtos&&) = delete;

        WindowsRtos& operator=(
            WindowsRtos&&) = delete;

        virtual ~WindowsRtos() = default;

        RtosTask::IRtosTask* CreateTask(
            TaskFunction_t taskFunction,
            const char* const name,
            uint32_t stackSize,
            uint8_t priority,
            uint8_t core,
            void* param) override;

        std::unique_ptr<M81::RtosQueue::RtosQueue> CreateQueue(
            uint32_t queueLength,
            uint32_t itemSize) override;
    };
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif
