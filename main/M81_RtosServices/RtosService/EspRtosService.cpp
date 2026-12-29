// @file EspRtosService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#include "EspRtosService.hpp"
#include "../RtosTask/EspRtosTask.hpp"
#include "../RtosQueue/EspRtosQueue.hpp"
#include "../../M80_Services/Intellisense/EspBypass.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include <memory>

namespace M81::RtosService
{
    EspRtosService::EspRtosService(
        M90::Assert::IAssert& assert)
    :
        RtosService(assert)
    {
        // No actions required
    }

    std::unique_ptr<M81::RtosTask::IRtosTask> EspRtosService::CreateTask(
        TaskFunction_t taskFunction,
        const char* name,
        uint32_t stackSize,
        uint8_t priority,
        uint8_t core,
        void* param /* = nullptr */)
    {
        // The task is started only when Start() is called, after all wiring and
        // initialization are complete.
        return std::make_unique<RtosTask::EspRtosTask>(
            GetAssert(), taskFunction, name, stackSize, priority, core, param);
    }

    std::unique_ptr<M81::RtosQueue::RtosQueue> EspRtosService::CreateQueue(
        uint32_t queueLength,
        uint32_t itemSize)
    {
        return std::make_unique<M81::RtosQueue::EspRtosQueue>(
            GetAssert(), queueLength, itemSize);
    }
}

#endif // ESP_PLATFORM
