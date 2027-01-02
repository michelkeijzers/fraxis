// @file Log.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "Log.hpp"
#include "../../M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M90_Utilities/Time/TimeUtilities.hpp"
#include <cstdio>
#include <array>
#ifdef _MSC_VER
#include <Windows.h>
#endif

namespace M90::Log
{
    static constexpr bool Log_ENABLED = true; // NOSONAR: needs to before the include

    Log::Log(M90::Time::ITimeUtilities &timeUtilities)
        : _logLevels(0xFFFFFFFF), _diagnosticsQueue(nullptr),
          _diagnosticsQueueWriter(nullptr), _indentation(0),
          _timeUtilities(timeUtilities)
    {
        // No actions required.
    }

    uint32_t Log::GetLogLevels()
    {
        return _logLevels;
    }

    void Log::SetLogLevels(
        uint32_t logLevels)
    {
        _logLevels = logLevels;
    }

    void Log::SetDiagnostics(
        M30::Diagnostics::DiagnosticsQueue& diagnosticsQueue,
        M00::Queues::DiagnosticsQueueWriter& diagnosticsQueueWriter)
    {
        _diagnosticsQueue = &diagnosticsQueue;
        _diagnosticsQueueWriter = &diagnosticsQueueWriter;
    }

    void Log::Entry(
        M30::Types::ETaskId taskId,
        std::string_view name)
    {
        if (Log_ENABLED)
        {
            std::array<char, BUFFER_SIZE> buffer{};
            // NOLINTNEXTLINE(modernize-use-std-format)
            snprintf( // NOSONAR S6494: std::format not usable on ESP32
                buffer.data(), buffer.size(), "%*s>%s\n",
                _indentation.load(std::memory_order_relaxed) * 2, "",
                name.data());
            OutputBuffer(taskId, M30::Types::ELogLevel::Debug, buffer.data());
            _indentation.fetch_add(1u, std::memory_order_relaxed);
        }
    }

    void Log::Exit(
        M30::Types::ETaskId taskId,
        std::string_view name)
    {
        if (Log_ENABLED)
        {
            std::array<char, BUFFER_SIZE> buffer{};
            _indentation.fetch_sub(1u, std::memory_order_relaxed);
            // NOLINTNEXTLINE(modernize-use-std-format)
            snprintf( // NOSONAR S6494: std::format not usable on ESP32
                buffer.data(), buffer.size(), "%*s<%s\n",
                _indentation.load(std::memory_order_relaxed) * 2, "",
                name.data());
            OutputBuffer(taskId, M30::Types::ELogLevel::Debug, buffer.data());
        }
    }

    void Log::Pointer(
        M30::Types::ETaskId taskId,
        std::string_view name, const void* pointer) // NOSONAR: void* to be flexible
    {
        if (Log_ENABLED)
        {
            std::array<char, BUFFER_SIZE> buffer{};
            // NOLINTNEXTLINE(modernize-use-std-format)
            snprintf( // NOSONAR S6494: std::format not usable on ESP32
                buffer.data(), buffer.size(), "%s: %*sPointer: %p\n",
                name.data(), _indentation.load(std::memory_order_relaxed) * 2,
                "", pointer);
            OutputBuffer(taskId, M30::Types::ELogLevel::Debug, buffer.data());
        }
    }

    void Log::UInt(
        M30::Types::ETaskId taskId,
        std::string_view name,
        unsigned int value)
    {
        if (Log_ENABLED)
        {
            std::array<char, BUFFER_SIZE> buffer{};
            // NOLINTNEXTLINE(modernize-use-std-format)
            snprintf( // NOSONAR S6494: std::format not usable on ESP32
                buffer.data(), buffer.size(), "%s: %ud\n", name.data(), value);
            OutputBuffer(taskId, M30::Types::ELogLevel::Debug, buffer.data());
        }
    }

    void Log::Int(
        M30::Types::ETaskId taskId,
        std::string_view name, int value)
    {
        if (Log_ENABLED)
        {
            std::array<char, BUFFER_SIZE> buffer{};
            // NOLINTNEXTLINE(modernize-use-std-format)
            snprintf( // NOSONAR S6494: std::format not usable on ESP32
                buffer.data(), buffer.size(), "%s: %d\n", name.data(), value);
            OutputBuffer(taskId, M30::Types::ELogLevel::Debug, buffer.data());
        }
    }

    void Log::IntAsBits(
        M30::Types::ETaskId taskId,
        std::string_view name,
        int value)
    {
        if (Log_ENABLED)
        {
            std::array<char, BUFFER_SIZE> buffer{};
            // Determine bit width needed
            constexpr int BITS = sizeof(int) * 8;  // 32 bits for int

            char bits[BITS + BITS / 4 + 1] = {};    //  NOSONAR 5945: std::array
            // room for spaces every 4 bits 
            int pos = 0;

            for (int i = BITS - 1; i >= 0; --i)
            {
                bits[pos++] = (value >> i)&  1 ? '1' : '0';
                // Add space after every 4 bits (except at the end)
                if (i % 4 == 0 && i != 0)
                    bits[pos++] = ' ';
            }
            bits[pos] = '\0';

            // NOLINTNEXTLINE(modernize-use-std-format)
            snprintf( // NOSONAR S6494: std::format not usable on ESP32
                buffer.data(), buffer.size(), "%.*s: %.*s\n",
                static_cast<int>(buffer.size() / 3), name.data(),
                static_cast<int>(buffer.size() / 3), bits);
            OutputBuffer(taskId, M30::Types::ELogLevel::Debug, buffer.data());
        }
    }


    void Log::Char(
        M30::Types::ETaskId taskId,
        std::string_view name,
        char value)
    {
        if (Log_ENABLED)
        {
            std::array<char, BUFFER_SIZE> buffer{};
            snprintf( // NOSONAR S6494 sprintf not on ESP32
                buffer.data(), buffer.size(), "%s: %c\n", name.data(), value);
            OutputBuffer(taskId, M30::Types::ELogLevel::Debug, buffer.data());
        }
    }

    void Log::String(
        M30::Types::ETaskId taskId,
        std::string_view name,
        std::string_view value)
    {
        if (Log_ENABLED)
        {
            std::array<char, BUFFER_SIZE> buffer{};
            snprintf( // NOSONAR S6494 sprintf not on ESP32
                buffer.data(), buffer.size(), "%s: %s\n", name.data(),
                value.data());
            OutputBuffer(taskId, M30::Types::ELogLevel::Debug, buffer.data());
        }
    }

    void Log::Text(
        M30::Types::ETaskId taskId,
        std::string_view text,
        M30::Types::ELogLevel logLevel /* = M30::Types::ELogLevel::Debug */)
    {
        if (Log_ENABLED)
        {
            std::array<char, BUFFER_SIZE> buffer{};
            snprintf( // NOSONAR S6494 sprintf not on ESP32
                buffer.data(), buffer.size(), "%s\n", text.data());
            OutputBuffer(taskId, logLevel, buffer.data());
        }
    }

    void Log::OutputBuffer([[maybe_unused]] M30::Types::ETaskId taskId,
                           [[maybe_unused]] M30::Types::ELogLevel logLevel,
                           [[maybe_unused]] const char *text)
    {
        if (Log_ENABLED)
        {
            if ((_diagnosticsQueueWriter != nullptr) && (text != nullptr))
            {
                auto timeStamp =
                    std::chrono::duration_cast<std::chrono::milliseconds>(
                        _timeUtilities.GetCurrentTimeInUs());
                _diagnosticsQueueWriter->SendLogEntry(taskId, timeStamp,
                                                      logLevel, text);
            }

#ifdef ESP_PLATFORM
            // Write to the console before the diagnostics task is ready, and
            // always write critical messages (for example, a boot-time assert).
            if ((text != nullptr) &&
                ((_diagnosticsQueueWriter == nullptr) ||
                 (logLevel == M30::Types::ELogLevel::Critical)))
            {
                std::fputs(text, stdout);
                std::fflush(stdout);
            }
#endif

#ifdef _MSC_VER
            if (text != nullptr)
            {
                OutputDebugStringA(text);
            }
#endif
        }
    }
}
