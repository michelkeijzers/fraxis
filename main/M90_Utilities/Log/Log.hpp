// @file Log.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "ILog.hpp"
#include "../../M30_Messages/Types.hpp"
#include <array>
#include <atomic>

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M30::Diagnostics { class DiagnosticsQueue; }
namespace M00::Queues { class DiagnosticsQueueWriter; }

namespace M90::Log
{
    class Log : public ILog
    {
    public:
        explicit Log(
            M90::Time::ITimeUtilities& timeUtilities);

        virtual ~Log() = default;

        uint32_t GetLogLevels() override;

        void SetLogLevels(
            uint32_t logLevels) override;

        void SetDiagnostics(
            M30::Diagnostics::DiagnosticsQueue& diagnosticsQueue,
            M00::Queues::DiagnosticsQueueWriter& diagnosticsQueueWriter) override;

        void Entry(
            M30::Types::ETaskId taskId,
            std::string_view name) override;

        void Exit(
            M30::Types::ETaskId taskId,
            std::string_view name) override;

        void Pointer(
            M30::Types::ETaskId taskId,
            std::string_view name,
            const void* pointer) override;

        void UInt(
            M30::Types::ETaskId taskId,
            std::string_view name,
            unsigned int value) override;

        void Int(
            M30::Types::ETaskId taskId,
            std::string_view name,
            int value) override;

        void IntAsBits(
            M30::Types::ETaskId taskId,
            std::string_view name,
            int value) override;

        void Char(
            M30::Types::ETaskId taskId,
            std::string_view name,
            char value) override;

        void String(
            M30::Types::ETaskId taskId,
            std::string_view name,
            std::string_view value) override;

        /// @inheritdoc
        void Text(
            M30::Types::ETaskId taskId,
            std::string_view text,
            M30::Types::ELogLevel logLevel) override;

    private:
        static constexpr uint8_t BUFFER_SIZE = 255;

        void OutputBuffer(
            M30::Types::ETaskId taskId,
            M30::Types::ELogLevel logLevel,
            const char* text);

        uint32_t _logLevels;

        M30::Diagnostics::DiagnosticsQueue* _diagnosticsQueue;
        
        M00::Queues::DiagnosticsQueueWriter* _diagnosticsQueueWriter;

        
        std::atomic<uint8_t> _indentation;

        M90::Time::ITimeUtilities& _timeUtilities;
    };
}
