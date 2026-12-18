// @file ILog.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/Types.hpp"
#include <string>

namespace M30::Diagnostics { class DiagnosticsQueue; }
namespace M00::Queues { class DiagnosticsQueueWriter; }

namespace M90::Log
{
    class ILog
    {
    public:
        virtual ~ILog() = default;

        virtual uint32_t GetLogLevels() = 0;

        virtual void SetLogLevels(
            uint32_t logLevels) = 0;

        virtual void SetDiagnostics(
            M30::Diagnostics::DiagnosticsQueue& diagnosticsQueue,
            M00::Queues::DiagnosticsQueueWriter& diagnosticsQueueWriter) = 0;

        virtual void Entry(
            M30::Types::ETaskId taskId,
            std::string_view name) = 0;

        virtual void Exit(
            M30::Types::ETaskId taskId,
            std::string_view name) = 0;

        virtual void Pointer(
            M30::Types::ETaskId taskId,
            std::string_view name,
            const void* pointer) = 0;

        virtual void UInt(
            M30::Types::ETaskId taskId,
            std::string_view name,
            unsigned int value) = 0;

        virtual void Int(
            M30::Types::ETaskId taskId,
            std::string_view name,
            int value) = 0;

        virtual void IntAsBits(
            M30::Types::ETaskId taskId,
            std::string_view name,
            int value) = 0;

        virtual void Char(
            M30::Types::ETaskId taskId,
            std::string_view name,
            char value) = 0;

        virtual void String(
            M30::Types::ETaskId taskId,
            std::string_view name,
            std::string_view value) = 0;

        /// @brief Logs a text message.
        /// @param taskId The task ID from which the log is generated.
        /// @param text The text message to log.
        /// @param logLevel The log level of the message. Text is also used for asserts where 
        /// Critical will be the log level. To make it easier for debug text logs, the default
        /// log level is debug.
        virtual void Text(
            M30::Types::ETaskId taskId,
            std::string_view text,
            M30::Types::ELogLevel logLevel = M30::Types::ELogLevel::Debug) = 0;
    };
}
