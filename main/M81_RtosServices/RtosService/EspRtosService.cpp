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
#include "esp_app_desc.h"
#include "esp_heap_caps.h"
#include "esp_system.h"
#include "sdkconfig.h"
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

    uint32_t EspRtosService::GetFreeHeapBytes()
    {
        return static_cast<uint32_t>(esp_get_free_heap_size());
    }

    uint32_t EspRtosService::GetMinimumFreeHeapBytes()
    {
        return static_cast<uint32_t>(esp_get_minimum_free_heap_size());
    }

    uint32_t EspRtosService::GetLargestFreeBlockBytes()
    {
        return static_cast<uint32_t>(
            heap_caps_get_largest_free_block(MALLOC_CAP_DEFAULT));
    }

    IRtosService::PlatformInfo EspRtosService::GetPlatformInfo()
    {
        const char* chip =
#ifdef CONFIG_IDF_TARGET_ESP32S3
            "ESP32-S3";
#else
            "ESP32";
#endif

        PlatformInfo info{};
        info.chip = chip;
        switch (esp_reset_reason())
        {
            case ESP_RST_POWERON:
                info.resetReason = "PowerOn";
                break;
            case ESP_RST_EXT:
                info.resetReason = "External";
                break;
            case ESP_RST_SW:
                info.resetReason = "Software";
                break;
            case ESP_RST_PANIC:
                info.resetReason = "Panic";
                break;
            case ESP_RST_INT_WDT:
            case ESP_RST_TASK_WDT:
            case ESP_RST_WDT:
                info.resetReason = "Watchdog";
                break;
            case ESP_RST_DEEPSLEEP:
                info.resetReason = "DeepSleep";
                break;
            case ESP_RST_BROWNOUT:
                info.resetReason = "Brownout";
                break;
            case ESP_RST_SDIO:
                info.resetReason = "SDIO";
                break;
            case ESP_RST_USB:
                info.resetReason = "USB";
                break;
            case ESP_RST_JTAG:
                info.resetReason = "JTAG";
                break;
            case ESP_RST_EFUSE:
                info.resetReason = "Efuse";
                break;
            case ESP_RST_PWR_GLITCH:
                info.resetReason = "PowerGlitch";
                break;
            case ESP_RST_CPU_LOCKUP:
                info.resetReason = "CpuLockup";
                break;
            default:
                info.resetReason = "Unknown";
                break;
        }
        const esp_app_desc_t* description = esp_app_get_description();
        info.version = (description != nullptr) ? description->version : "unknown";
        info.buildDate = (description != nullptr) ? description->date : "unknown";
        info.buildTime = (description != nullptr) ? description->time : "unknown";
#ifdef FRAXIS_GIT_COMMIT
        info.commit = FRAXIS_GIT_COMMIT;
#else
        info.commit = "unknown";
#endif
        info.idfVersion =
            (description != nullptr) ? description->idf_ver : "unknown";
#ifdef CONFIG_ESP_DEFAULT_CPU_FREQ_MHZ
        info.cpuMHz = static_cast<uint32_t>(CONFIG_ESP_DEFAULT_CPU_FREQ_MHZ);
#else
        info.cpuMHz = 0u;
#endif
        return info;
    }
}

#endif // ESP_PLATFORM
