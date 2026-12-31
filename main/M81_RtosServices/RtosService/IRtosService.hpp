// @file IRtosService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M80_Services/Service.hpp"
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
        class IRtosTask;
    }
}

namespace M90::Assert
{
    class IAssert;
}

namespace M81::RtosService
{
    class IRtosService : public M80::IService
    {
    public:
        using TaskFunction_t = void (*)(void*);

        struct PlatformInfo
        {
            const char* chip;
            const char* resetReason;
            const char* version;
            uint32_t cpuMHz;
            const char* buildDate;
            const char* buildTime;
            const char* commit;
            const char* idfVersion;
        };

        virtual ~IRtosService() = default;

        virtual std::unique_ptr<M81::RtosTask::IRtosTask> CreateTask(
            TaskFunction_t taskFunction,
            const char* name,
            uint32_t stackSize,
            uint8_t priority,
            uint8_t core,
            void* param) = 0;

        virtual std::unique_ptr<M81::RtosQueue::RtosQueue> CreateQueue(
            uint32_t queueLength,
            uint32_t itemSize) = 0;

        virtual uint32_t GetFreeHeapBytes() = 0;

        virtual uint32_t GetMinimumFreeHeapBytes() = 0;

        virtual uint32_t GetLargestFreeBlockBytes() = 0;

        virtual PlatformInfo GetPlatformInfo() = 0;
    };
}
