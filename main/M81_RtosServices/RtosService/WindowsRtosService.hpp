// @file WindowsRtosService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "RtosService.hpp"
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

namespace M81::RtosService
{
    class WindowsRtosService : public RtosService
    {
    public:
        explicit WindowsRtosService(
            M90::Assert::IAssert& assert);

        WindowsRtosService& operator=(
            const WindowsRtosService&) = delete;

        WindowsRtosService(
            WindowsRtosService&&) = delete;

        WindowsRtosService& operator=(
            WindowsRtosService&&) = delete;

        virtual ~WindowsRtosService() = default;

        std::unique_ptr<M81::RtosTask::IRtosTask> CreateTask(
            TaskFunction_t taskFunction,
            const char* const name,
            uint32_t stackSize,
            uint8_t priority,
            uint8_t core,
            void* param) override;

        std::unique_ptr<M81::RtosQueue::RtosQueue> CreateQueue(
            uint32_t queueLength,
            uint32_t itemSize) override;

        uint32_t GetFreeHeapBytes() override;

        uint32_t GetMinimumFreeHeapBytes() override;

        uint32_t GetLargestFreeBlockBytes() override;

        PlatformInfo GetPlatformInfo() override;
    };
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif
