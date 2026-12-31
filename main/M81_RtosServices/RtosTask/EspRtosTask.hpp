// @file EspRtosTask.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#pragma once

#include "RtosTask.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace M81::RtosTask
{
    class EspRtosTask : public RtosTask
    {
    public:
        EspRtosTask(
            M90::Assert::IAssert& assert,
            TaskFunction_t taskFunction,
            const char* name,
            uint32_t stackSize,
            uint8_t priority,
            uint8_t core,
            void* param);

        ~EspRtosTask();

        void Start() override;

        bool DelayTask(
            uint32_t ms) override;

        uint32_t GetTaskTickCount() override;

        uint32_t GetStackFreeBytes() override;

    private:
        TaskFunction_t _taskFunction;

        const char* _name;

        uint32_t _stackSize;

        uint8_t _priority;

        uint8_t _core;

        void* _param;

        TaskHandle_t _taskHandle;
    };
}

#endif // ESP_PLATFORM
