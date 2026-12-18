// @file DiagnosticsManager.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M30_Messages/Types.hpp"
#include "../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include <cstdlib>
#include <chrono>
#include <array>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M00
{
    class DiagnosticsManager
    {
    public:
        DiagnosticsManager(
            M90::Assert::IAssert& assert,
            M90::String::IStringUtilities& stringUtilities);

        DiagnosticsManager(
            const DiagnosticsManager&) = delete;
    
        DiagnosticsManager& operator=(
            const DiagnosticsManager&) = delete;
    
        DiagnosticsManager(
            DiagnosticsManager&&) = delete;
    
        DiagnosticsManager& operator=(
            DiagnosticsManager&&) = delete;

        virtual ~DiagnosticsManager() = default;

        #pragma pack(push, 1)
        struct TaskDataStruct
        {
            uint8_t  taskId = 0;
            std::chrono::microseconds timeStamp = {};
            uint32_t stackSize = 0;
        };
        #pragma pack(pop)

        void OnTaskData(
            M30::Types::ETaskId taskId = M30::Types::ETaskId::ApplicationsTask, 
            std::chrono::microseconds timeStamp = {}, 
            uint32_t stackSize = 0);

        #pragma pack(push, 1)
        struct LogEntryStruct
        {
            uint8_t  taskId = 0;
            std::chrono::microseconds timeStamp = {};
            uint8_t  logLevel = 0;
            std::array<char, M30::Diagnostics::DiagnosticsQueue::MAX_LOG_ENTRY_TEXT_LENGTH> 
                text = {};
        };
        #pragma pack(pop)

        void OnLogEntry(
            M30::Types::ETaskId taskId = M30::Types::ETaskId::ApplicationsTask, 
            std::chrono::microseconds timeStamp = {}, 
            M30::Types::ELogLevel logLevel = M30::Types::ELogLevel::Debug,
            const char* text = nullptr);

    private:
        M90::Assert::IAssert& _assert;

        M90::String::IStringUtilities& _stringUtilities;
    };
}
