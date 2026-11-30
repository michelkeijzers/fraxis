#pragma once

#include "../../../main/M90_Utilities/Assert/IAssert.hpp"
#include "../../../main/M90_Utilities/Log/ILog.hpp"
#include <cstdlib>

namespace M90::UnitTests
{
    class TestAssert : public M90::Assert::IAssert
    {
    public:
        [[noreturn]] void Fail(
            Types::ETaskId,
            std::string_view,
            std::source_location) override
        {
            std::abort();
        }

        void IsTrue(Types::ETaskId, bool, std::string_view, std::source_location) override {}
        void IsFalse(Types::ETaskId, bool, std::string_view, std::source_location) override {}
        void IsNotNullptr(Types::ETaskId, void*, std::string_view, std::source_location) override {}
        void IsNotNullptr(Types::ETaskId, const void*, std::string_view, std::source_location) override {}
        void IsEsp32Pin(Types::ETaskId, uint8_t, std::string_view, std::source_location) override {}

        std::string ToString(uint32_t value) override
        {
            return std::to_string(value);
        }

        void Equals(Types::ETaskId, uint32_t, uint32_t, std::string_view, std::source_location) override {}
        void Equals(Types::ETaskId, int, int, std::string_view, std::source_location) override {}
        void NotEquals(Types::ETaskId, uint32_t, uint32_t, std::string_view, std::source_location) override {}
        void IsNot0(Types::ETaskId, uint32_t, std::string_view, std::source_location) override {}
        void IsBetween(Types::ETaskId, uint32_t, uint32_t, uint32_t, std::string_view, std::source_location) override {}
        void AreUnique(Types::ETaskId, std::span<uint8_t>, std::string_view, std::source_location) override {}
    };

    class TestLog : public M90::Log::ILog
    {
    public:
        uint32_t GetLogLevels() override { return 0; }
        void SetLogLevels(uint32_t) override {}
        void SetDiagnostics(DiagnosticsQueue&, DiagnosticsQueueWriter&) override {}
        void Entry(Types::ETaskId, std::string_view) override {}
        void Exit(Types::ETaskId, std::string_view) override {}
        void Pointer(Types::ETaskId, std::string_view, const void*) override {}
        void UInt(Types::ETaskId, std::string_view, unsigned int) override {}
        void Int(Types::ETaskId, std::string_view, int) override {}
        void IntAsBits(Types::ETaskId, std::string_view, int) override {}
        void Char(Types::ETaskId, std::string_view, char) override {}
        void String(Types::ETaskId, std::string_view, std::string_view) override {}
        void Text(Types::ETaskId, std::string_view, Types::ELogLevel) override {}
    };
}
