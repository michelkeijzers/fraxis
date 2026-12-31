// @file DiagnosticsManager.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M30_Messages/Types.hpp"
#include "../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include <cstdlib>
#include <chrono>
#include <cstddef>
#include <cstdint>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M80::UartService
{
    class IUartService;
}

namespace M00
{
    class DiagnosticsManager
    {
    public:
        DiagnosticsManager(
            M90::Assert::IAssert& assert,
            M90::String::IStringUtilities& stringUtilities,
            M80::UartService::IUartService& uart);

        DiagnosticsManager(
            const DiagnosticsManager&) = delete;
    
        DiagnosticsManager& operator=(
            const DiagnosticsManager&) = delete;
    
        DiagnosticsManager(
            DiagnosticsManager&&) = delete;
    
        DiagnosticsManager& operator=(
            DiagnosticsManager&&) = delete;

        virtual ~DiagnosticsManager() = default;

        void OnStackData(
            M30::Types::ETaskId taskId = M30::Types::ETaskId::ApplicationsTask, 
            std::chrono::microseconds timeStamp = {}, 
            uint32_t freeBytes = 0);

        void OnLogEntry(
            M30::Types::ETaskId taskId = M30::Types::ETaskId::ApplicationsTask, 
            std::chrono::microseconds timeStamp = {}, 
            M30::Types::ELogLevel logLevel = M30::Types::ELogLevel::Debug,
            const char* text = nullptr);

        void OnMemoryData(
            M30::Types::ETaskId taskId = M30::Types::ETaskId::System,
            std::chrono::microseconds timeStamp = {},
            uint32_t heapFree = 0,
            uint32_t heapMinFree = 0,
            uint32_t largestFreeBlock = 0);

        void OnQueueData(
            M30::Types::ETaskId taskId = M30::Types::ETaskId::DiagnosticsTask,
            std::chrono::microseconds timeStamp = {},
            const char* queueName = nullptr,
            uint16_t filled = 0,
            uint16_t capacity = 0,
            uint32_t dropped = 0);

        void OnApplicationData(
            M30::Types::ETaskId taskId = M30::Types::ETaskId::ApplicationsTask,
            std::chrono::microseconds timeStamp = {},
            const char* appName = nullptr,
            M30::Types::EApplicationState state = M30::Types::EApplicationState::Idle,
            uint32_t timeInStateMs = 0);

        void OnInfo(
            M30::Types::ETaskId taskId = M30::Types::ETaskId::System,
            std::chrono::microseconds timeStamp = {},
            const char* key = nullptr,
            const char* value = nullptr);

    private:
        M90::Assert::IAssert& _assert;

        M90::String::IStringUtilities& _stringUtilities;

        M80::UartService::IUartService& _uart;
    };
}
