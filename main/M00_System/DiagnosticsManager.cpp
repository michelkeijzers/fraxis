// @file DiagnosticsManager.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsManager.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include "../M90_Utilities/String/StringUtilities.hpp"
#include <string>
#include <chrono>
#include <span>

namespace M00
{
    DiagnosticsManager::DiagnosticsManager(
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities)
    :   
        _assert(assert),
        _stringUtilities(stringUtilities)
    {
        // No functionality required.
    }

    void DiagnosticsManager::OnTaskData(
        M30::Types::ETaskId taskId, 
        std::chrono::microseconds timeStamp,
        uint32_t stackSize)
    {
        TaskDataStruct taskData
        {
            static_cast<uint8_t>(taskId),
            timeStamp,
            stackSize
        };
    
        auto bytes = std::as_bytes(std::span{& taskData, 1 });
        // TODO: Via usb (?)_uart.Send(bytes);
    }

    void DiagnosticsManager::OnLogEntry(
        M30::Types::ETaskId taskId, 
        std::chrono::microseconds timeStamp,
        M30::Types::ELogLevel logLevel,
        const char* text)
    {
        _assert.IsNotNullptr(taskId, text, "text");

        LogEntryStruct logEntry
        {
            static_cast<uint8_t>(taskId),
            timeStamp,
            static_cast<uint8_t>(logLevel),
            {}
        };

        _stringUtilities.CopyToBuffer(
            std::string_view { text }, 
            logEntry.text.data(), 
            M30::Diagnostics::DiagnosticsQueue::MAX_LOG_ENTRY_TEXT_LENGTH);
    
        // TODO: via USB: _uart.Send(std::as_bytes(std::span{& logEntry, 1 }));
    }
}
