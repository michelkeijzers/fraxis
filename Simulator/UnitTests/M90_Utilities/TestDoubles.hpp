#pragma once

#include "../../../main/M90_Utilities/Assert/IAssert.hpp"
#include "../../../main/M90_Utilities/Log/ILog.hpp"
#include <cstdint>
#include <cstdlib>
#include <string>

namespace M90::UnitTests
{
    class TestAssert : public M90::Assert::IAssert
    {
    public:
        [[noreturn]] void Fail(
            M30::Types::ETaskId,
            std::string_view,
            std::source_location) override
        {
            ++failCalls;
            std::abort();
        }

        void IsTrue(
            M30::Types::ETaskId,
            bool condition,
            std::string_view,
            std::source_location) override
        {
            ++isTrueCalls;
            lastIsTrueCondition = condition;
        }

        void IsFalse(
            M30::Types::ETaskId,
            bool condition,
            std::string_view,
            std::source_location) override
        {
            ++isFalseCalls;
            lastIsFalseCondition = condition;
        }

        void IsNotNullptr(
            M30::Types::ETaskId,
            void* pointer,
            std::string_view,
            std::source_location) override
        {
            ++isNotNullptrCalls;
            lastPointer = pointer;
        }

        void IsNotNullptr(
            M30::Types::ETaskId,
            const void* pointer,
            std::string_view,
            std::source_location) override
        {
            ++isNotNullptrCalls;
            lastPointer = pointer;
        }

        void IsEsp32Pin(
            M30::Types::ETaskId,
            uint8_t pin,
            std::string_view,
            std::source_location) override
        {
            ++isEsp32PinCalls;
            lastPin = pin;
        }

        std::string ToString(uint32_t value) override
        {
            return std::to_string(value);
        }

        void Equals(
            M30::Types::ETaskId,
            uint32_t real,
            uint32_t expected,
            std::string_view,
            std::source_location) override
        {
            ++equalsCalls;
            lastEqualsPassed = (real == expected);
        }

        void Equals(
            M30::Types::ETaskId,
            int real,
            int expected,
            std::string_view,
            std::source_location) override
        {
            ++equalsCalls;
            lastEqualsPassed = (real == expected);
        }

        void NotEquals(
            M30::Types::ETaskId,
            uint32_t real,
            uint32_t expected,
            std::string_view,
            std::source_location) override
        {
            ++notEqualsCalls;
            lastNotEqualsPassed = (real != expected);
        }

        void IsNot0(
            M30::Types::ETaskId,
            uint32_t real,
            std::string_view,
            std::source_location) override
        {
            ++notEqualsCalls;
            lastNotEqualsPassed = (real != 0);
        }

        void IsBetween(
            M30::Types::ETaskId,
            uint32_t value,
            uint32_t minValueIncluding,
            uint32_t maxValueExcluding,
            std::string_view,
            std::source_location) override
        {
            ++isBetweenCalls;
            lastBetweenPassed =
                (value >= minValueIncluding) && (value < maxValueExcluding);
        }

        void AreUnique(
            M30::Types::ETaskId,
            std::span<uint8_t>,
            std::string_view,
            std::source_location) override
        {
            ++areUniqueCalls;
        }

        int failCalls = 0;
        int isTrueCalls = 0;
        bool lastIsTrueCondition = false;
        int isFalseCalls = 0;
        bool lastIsFalseCondition = false;
        int isNotNullptrCalls = 0;
        const void* lastPointer = nullptr;
        int isEsp32PinCalls = 0;
        uint8_t lastPin = 0;
        int equalsCalls = 0;
        bool lastEqualsPassed = false;
        int notEqualsCalls = 0;
        bool lastNotEqualsPassed = false;
        int isBetweenCalls = 0;
        bool lastBetweenPassed = false;
        int areUniqueCalls = 0;
    };

    class TestLog : public M90::Log::ILog
    {
    public:
        uint32_t GetLogLevels() override
        {
            return logLevels;
        }

        void SetLogLevels(uint32_t value) override
        {
            logLevels = value;
        }

        void SetDiagnostics(
            M30::Diagnostics::DiagnosticsQueue&,
            M00::Queues::DiagnosticsQueueWriter&) override
        {
        }

        void Entry(M30::Types::ETaskId, std::string_view) override
        {
            ++entryCalls;
        }

        void Exit(M30::Types::ETaskId, std::string_view) override
        {
            ++exitCalls;
        }

        void Pointer(M30::Types::ETaskId, std::string_view, const void*) override
        {
            ++pointerCalls;
        }

        void UInt(M30::Types::ETaskId, std::string_view, unsigned int) override
        {
            ++uIntCalls;
        }

        void Int(M30::Types::ETaskId, std::string_view, int) override
        {
            ++intCalls;
        }

        void IntAsBits(M30::Types::ETaskId, std::string_view, int) override
        {
            ++intAsBitsCalls;
        }

        void Char(M30::Types::ETaskId, std::string_view, char) override
        {
            ++charCalls;
        }

        void String(M30::Types::ETaskId, std::string_view, std::string_view) override
        {
            ++stringCalls;
        }

        void Text(
            M30::Types::ETaskId taskId,
            std::string_view text,
            M30::Types::ELogLevel logLevel) override
        {
            ++textCalls;
            lastTaskId = taskId;
            lastText = std::string(text);
            lastLogLevel = logLevel;
        }

        uint32_t logLevels = 0;
        int entryCalls = 0;
        int exitCalls = 0;
        int pointerCalls = 0;
        int uIntCalls = 0;
        int intCalls = 0;
        int intAsBitsCalls = 0;
        int charCalls = 0;
        int stringCalls = 0;
        int textCalls = 0;
        M30::Types::ETaskId lastTaskId = M30::Types::ETaskId::System;
        std::string lastText;
        M30::Types::ELogLevel lastLogLevel = M30::Types::ELogLevel::Debug;
    };
}
