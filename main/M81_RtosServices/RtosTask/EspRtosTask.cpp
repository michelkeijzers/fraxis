// @file EspRtosTask.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#include "EspRtosTask.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "../RtosQueue/EspRtosQueue.hpp"
#include "../../M80_Services/Intellisense/EspBypass.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"

namespace M81::RtosTask
{
    EspRtosTask::EspRtosTask(
        M90::Assert::IAssert& assert,
        TaskFunction_t taskFunction,
        const char* name,
        uint32_t stackSize,
        uint8_t priority,
        uint8_t core,
        void* param)
    :
        RtosTask(assert),
        _taskFunction(taskFunction),
        _name(name),
        _stackSize(stackSize),
        _priority(priority),
        _core(core),
        _param(param),
        _taskHandle(nullptr)
    {
        // No functionality required.
    }

    EspRtosTask::~EspRtosTask()
    {
        if (_taskHandle != nullptr)
        {
            vTaskDelete(_taskHandle);
        }
    }

    void EspRtosTask::Start()
    {
        if (_taskHandle != nullptr)
        {
            return;
        }

        // ESP-IDF xTaskCreatePinnedToCore expects the stack size in bytes.
        BaseType_t result = TASK_CREATE(
            _taskFunction,   // Task entry function
            _name,           // Task name
            _stackSize,      // Stack size in bytes
            _param,          // Parameter
            _priority,       // Priority
            &_taskHandle,    // Task handle
            _core            // Core ID (0 or 1)
        );

        GetAssert().Equals(
            M30::Types::ETaskId::System,
            result,
            pdPASS,
            "Failed to create task");

        if (result != pdPASS)
        {
            _taskHandle = nullptr;
        }
    }

    bool EspRtosTask::DelayTask(
        uint32_t ms)
    {
        TickType_t ticks = pdMS_TO_TICKS(ms);
        if ((ms > 0U) && (ticks == 0U))
        {
            ticks = 1U;
        }
        vTaskDelay(ticks);
        return true;
    }

    uint32_t EspRtosTask::GetTaskTickCount()
    {
        return static_cast<uint32_t>(xTaskGetTickCount() * portTICK_PERIOD_MS);
    }

    uint32_t EspRtosTask::GetStackFreeBytes()
    {
        // ESP-IDF returns the minimum free stack bytes of the current task.
        return static_cast<uint32_t>(uxTaskGetStackHighWaterMark(nullptr));
    }
}

#endif // ESP_PLATFORM
