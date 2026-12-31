// @file WindowsRtosService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "../RtosTask/WindowsRtosTask.hpp"
#include "../RtosQueue/WindowsRtosQueue.hpp"
#include "WindowsRtosService.hpp"
#include "windows.h" // NOSONAR S3806 non portable path
#include <thread>
#include <memory>

namespace M81::RtosService
{
    WindowsRtosService::WindowsRtosService(
        M90::Assert::IAssert& assert)
    :
        RtosService(assert)
    {
        // No actions required
    }

    std::unique_ptr<M81::RtosTask::IRtosTask> WindowsRtosService::CreateTask(
        TaskFunction_t taskFunction, // NOSONAR Task Function
        const char* const /* name */,
        uint32_t /* stackSize */,
        uint8_t /* priority */,
        uint8_t /* core */,
        void* param) // NOSONAR: S5008: void *) 
    {
        return std::make_unique<RtosTask::WindowsRtosTask>(
            GetAssert(), taskFunction, param);
    }

    std::unique_ptr<M81::RtosQueue::RtosQueue> WindowsRtosService::CreateQueue(
        uint32_t queueLength,
        uint32_t itemSize)
    {
        return std::make_unique<RtosQueue::WindowsRtosQueue>(
            GetAssert(), queueLength, itemSize);
    }

    uint32_t WindowsRtosService::GetFreeHeapBytes()
    {
        // The Windows simulator has no heap to measure.
        return 0;
    }

    uint32_t WindowsRtosService::GetMinimumFreeHeapBytes()
    {
        // The Windows simulator has no heap to measure.
        return 0;
    }

    uint32_t WindowsRtosService::GetLargestFreeBlockBytes()
    {
        // The Windows simulator has no heap to measure.
        return 0;
    }

    IRtosService::PlatformInfo WindowsRtosService::GetPlatformInfo()
    {
#ifdef FRAXIS_GIT_COMMIT
        const char* commit = FRAXIS_GIT_COMMIT;
#else
        const char* commit = "unknown";
#endif
        return { "Simulator", "Unknown", "simulator", 0u,
            __DATE__, __TIME__, commit, "none" };
    }
}
