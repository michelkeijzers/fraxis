// @file HostRtosService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "../RtosTask/HostRtosTask.hpp"
#include "../RtosQueue/HostRtosQueue.hpp"
#include "HostRtosService.hpp"
#include <memory>

namespace M81::RtosService
{
    HostRtosService::HostRtosService(
        M90::Assert::IAssert& assert)
    :
        RtosService(assert)
    {
        // No actions required
    }

    std::unique_ptr<M81::RtosTask::IRtosTask> HostRtosService::CreateTask(
        TaskFunction_t taskFunction, // NOSONAR Task Function
        const char* const /* name */,
        uint32_t /* stackSize */,
        uint8_t /* priority */,
        uint8_t /* core */,
        void* param) // NOSONAR: S5008: void *) 
    {
        return std::make_unique<RtosTask::HostRtosTask>(
            GetAssert(), taskFunction, param);
    }

    std::unique_ptr<M81::RtosQueue::RtosQueue> HostRtosService::CreateQueue(
        uint32_t queueLength,
        uint32_t itemSize)
    {
        return std::make_unique<RtosQueue::HostRtosQueue>(
            GetAssert(), queueLength, itemSize);
    }

    uint32_t HostRtosService::GetFreeHeapBytes()
    {
        // The host simulator has no heap to measure.
        return 0;
    }

    uint32_t HostRtosService::GetMinimumFreeHeapBytes()
    {
        // The host simulator has no heap to measure.
        return 0;
    }

    uint32_t HostRtosService::GetLargestFreeBlockBytes()
    {
        // The host simulator has no heap to measure.
        return 0;
    }

    IRtosService::PlatformInfo HostRtosService::GetPlatformInfo()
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
