// @file EspRtosService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#pragma once

#include "RtosService.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <memory>

namespace RtosTask
{
    class RtosTask;
}

namespace RtosQueue
{
    class RtosQueue;
}

namespace M81::RtosService
{
    class EspRtosService : public RtosService
    {
    public:
        explicit EspRtosService(
            M90::Assert::IAssert& assert);

        EspRtosService(
            const EspRtosService&) = delete;

        EspRtosService& operator=(
            const EspRtosService&) = delete;

        EspRtosService(
            EspRtosService&&) = delete;

        EspRtosService& operator=(
            EspRtosService&&) = delete;

        virtual ~EspRtosService() = default;

        std::unique_ptr<M81::RtosTask::IRtosTask> CreateTask(
            TaskFunction_t taskFunction,
            const char* name,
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

#endif // ESP_PLATFORM
