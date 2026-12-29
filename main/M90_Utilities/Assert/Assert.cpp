// @file Assert.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "Assert.hpp"
#include <cstdlib>

#include "../Log/Log.hpp"
#include <string>
#include <unordered_set>
#include <utility>

namespace M90::Assert
{
    Assert::Assert(
        M90::Log::ILog& log)
    :
        _log(log)
    {
        // No functionality required.
    }

    void Assert::Fail(
        M30::Types::ETaskId taskId,
        std::string_view message,
        std::source_location sourceLocation)
    {
#if ASSERTS_ENABLED
        _log.Text(
            taskId,
            std::string( // NOSONAR ESP32 has unreliable std::format
                sourceLocation.file_name()) + ":" +
            std::to_string(sourceLocation.line()), // NOSONAR ESP32 has unreliable std::format
            M30::Types::ELogLevel::Critical);
        _log.Text(
            taskId,
            std::string(ASSERT) + std::string(message) + "!",
            M30::Types::ELogLevel::Critical);
        Halt();
#endif // ASSERTS_ENABLED
    }

    void Assert::IsTrue(
        M30::Types::ETaskId taskId,
        bool condition,
        std::string_view message,
        std::source_location sourceLocation)
    {
#if ASSERTS_ENABLED
        if (!condition)
        {
            _log.Text(
                taskId,
                std::string( // NOSONAR ESP32 has unreliable std::format
                    sourceLocation.file_name()) + ":" +
                std::to_string(sourceLocation.line()), // NOSONAR ESP32 has unreliable std::format
                M30::Types::ELogLevel::Critical);
            _log.Text(
                taskId,
                std::string(ASSERT) + std::string(message) + "!",
                M30::Types::ELogLevel::Critical);
            Halt();
        }
#endif // ASSERTS_ENABLED
    }

    void Assert::IsFalse(
        M30::Types::ETaskId taskId,
        bool condition,
        std::string_view message,
        std::source_location sourceLocation)
    {
#if ASSERTS_ENABLED
        if (condition)
        {
            _log.Text(
                taskId,
                std::string(sourceLocation.file_name()) + ":" + // NOSONAR S6185: std::string 
                                                                // instead of format
                std::to_string(sourceLocation.line()),  // NOSONAR S6185: std::string instead of 
                                                        // format
                M30::Types::ELogLevel::Critical);

            _log.Text(
                taskId,
                std::string(ASSERT) + std::string(message) + "!",
                M30::Types::ELogLevel::Critical);
            Halt();
        }
#endif // ASSERTS_ENABLED
    }

    void Assert::IsNotNullptr(
        M30::Types::ETaskId taskId,
        void* pointer, // NOSONAR: meant to handle any type
        std::string_view variableName,
        std::source_location sourceLocation)
    {
#if ASSERTS_ENABLED
        IsNotNullptr(taskId, static_cast<const void*>(pointer), variableName,
            sourceLocation);
#endif // ASSERTS_ENABLED
    }

    void Assert::IsNotNullptr(
        M30::Types::ETaskId taskId,
        const void* pointer, // NOSONAR: meant to handle any type
        std::string_view variableName,
        std::source_location sourceLocation)
    {
#if ASSERTS_ENABLED
        if (pointer == nullptr)
        {
            _log.Text(
                taskId,
                std::string(sourceLocation.file_name()) + ":" + // NOSONAR S1685 : std::string 
                                                                // instead of format
                std::to_string(sourceLocation.line()),  // NOSONAR S1685 : std::string instead of 
                                                        // format
                M30::Types::ELogLevel::Critical);
            _log.Text(
                taskId,
                std::string(ASSERT) + std::string(variableName) + " is nullptr!",
                M30::Types::ELogLevel::Critical);
            Halt();
        }
#endif // ASSERTS_ENABLED
    }

    void Assert::IsEsp32Pin(
        M30::Types::ETaskId taskId,
        uint8_t pin,
        std::string_view message,
        std::source_location sourceLocation)
    {
#if ASSERTS_ENABLED
        // ESP32-S3 GPIO numbers are 0-21 and 26-48. Pins 22-25 do not exist.
        // Pin 0 is valid and is used for I2S WS (with a pull-up).
        bool isPinValid = ((pin <= 21) || (pin >= 26 && pin <= 48));

        if (!isPinValid)
        {
            _log.Text(
                taskId,
                std::string(sourceLocation.file_name()) + ":" + // NOSONAR S6185: std::string 
                                                                // instead of format
                std::to_string(sourceLocation.line()),  // NOSONAR: std::string instead of format
                M30::Types::ELogLevel::Critical);
            _log.Text(
                taskId,
                std::string(ASSERT) + "Do not use pin" + // NOSONAR : std::string instead of format
                std::to_string(pin) // NOSONAR ESP32 has unreliable std::format
                + "on ESP32 S3! " +
                std::string(message), M30::Types::ELogLevel::Critical);
            Halt();
        }
#endif // ASSERTS_ENABLED
    }

    void Assert::IsBetween(
        M30::Types::ETaskId taskId,
        uint32_t value,
        uint32_t minValueIncluding,
        uint32_t maxValueExcluding,
        std::string_view message,
        std::source_location sourceLocation)
    {
#if ASSERTS_ENABLED
        IsTrue(taskId,
            (value >= minValueIncluding) && (value < maxValueExcluding),
            message, 
            sourceLocation);
#endif // ASSERTS_ENABLED
    }

    void Assert::AreUnique(
        M30::Types::ETaskId taskId,
        std::span<uint8_t> span,
        std::string_view message,
        std::source_location sourceLocation)
    {
#if ASSERTS_ENABLED
        std::unordered_set<uint8_t> seen;
        for (uint8_t value : span)
        {
            IsTrue(taskId, !seen.contains(value), message, sourceLocation);
            seen.insert(value);
        }
#endif // ASSERTS_ENABLED
    }

    void Assert::Halt()
    {
#if ASSERTS_ENABLED
        abort();
        while (true);
        // Wait forever.
#endif // ASSERTS_ENABLED
    }

    std::string Assert::ToString(
        uint32_t value)
    {
#if ASSERTS_ENABLED
        return std::to_string(value);
#else
        return "";
#endif // ASSERTS_ENABLED
    }

    void Assert::Equals(
        M30::Types::ETaskId taskId,
        uint32_t real,
        uint32_t expected,
        std::string_view variableName,
        std::source_location sourceLocation)
    {
#if ASSERTS_ENABLED

        if (!std::cmp_equal(real, expected))
        {
            // NOLINTNEXTLINE(modernize-use-std-format)
            _log.Text(
                taskId,
                std::string(sourceLocation.file_name()) + // NOSONAR S6185 format
                ":" + std::to_string(sourceLocation.line()),
                M30::Types::ELogLevel::Critical);
            _log.Text(
                taskId, std::string(ASSERT) + std::string(variableName) +
                " is expected to be " + ToString(expected) +
                " but is " + ToString(real) + "!",
                M30::Types::ELogLevel::Critical);
            Halt();
        }
#endif // ASSERTS_ENABLED
    }

    void Assert::Equals(
        M30::Types::ETaskId taskId,
        int real,
        int expected,
        std::string_view variableName,
        std::source_location sourceLocation)
    {
#if ASSERTS_ENABLED

        if (!std::cmp_equal(real, expected))
        {
            // NOLINTNEXTLINE(modernize-use-std-format)
            _log.Text(
                taskId,
                std::string(sourceLocation.file_name()) + // NOSONAR S6185 format
                ":" + std::to_string(sourceLocation.line()),
                M30::Types::ELogLevel::Critical);
            _log.Text(
                taskId, std::string(ASSERT) + std::string(variableName) +
                " is expected to be " + ToString(static_cast<uint32_t>(expected)) +
                " but is " + ToString(static_cast<uint32_t>(real)) + "!",
                M30::Types::ELogLevel::Critical);
            Halt();
        }
#endif // ASSERTS_ENABLED
    }
    void Assert::NotEquals(
        M30::Types::ETaskId taskId,
        uint32_t real,
        uint32_t expected,
        std::string_view variableName,
        std::source_location sourceLocation)
    {
#if ASSERTS_ENABLED
        if (real == expected)
        {
            // NOLINTNEXTLINE(modernize-use-std-format)
            _log.Text(
                taskId,
                std::string(  // NOSONAR ESP32 has unreliable std::format
                    sourceLocation.file_name()) +
                ":" + // NOSONAR S6185 format
                std::to_string(sourceLocation.line()),
                M30::Types::ELogLevel::Critical);
            _log.Text(
                taskId,
                std::string(ASSERT) + // NOSONAR ESP32 has unreliable std::format
                std::string(variableName) +
                " is not expected to be " +
                std::to_string(expected) + "!",
                M30::Types::ELogLevel::Critical);
            Halt();
        }
#endif // ASSERTS_ENABLED
    }

    void Assert::IsNot0(
        M30::Types::ETaskId taskId,
        uint32_t real,
        std::string_view variableName,
        std::source_location sourceLocation)
    {
#if ASSERTS_ENABLED
        NotEquals(taskId, real, 0, variableName, sourceLocation);
#endif // ASSERTS_ENABLED
    }
}
