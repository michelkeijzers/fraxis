// @file Assert.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#define ASSERTS_ENABLED 1

#include "IAssert.hpp" 
#include "../../M30_Messages/Types.hpp"
#include <string>
#include <source_location>

namespace M90::Assert
{
    class Assert : public IAssert
    {
    public:
        explicit Assert(
            M90::Log::ILog& log);

        [[noreturn]] void Fail(
            M30::Types::ETaskId taskId,
            std::string_view message,
            std::source_location sourceLocation) override;

        void IsTrue(
            M30::Types::ETaskId taskId,
            bool condition,
            std::string_view message,
            std::source_location sourceLocation) override;

        void IsFalse(
            M30::Types::ETaskId taskId,
            bool condition,
            std::string_view message,
            std::source_location sourceLocation) override;

        void IsNotNullptr(
            M30::Types::ETaskId taskId,
            void* pointer,
            std::string_view variableName,
            std::source_location sourceLocation) override;

        void IsNotNullptr(
            M30::Types::ETaskId taskId,
            const void* pointer,
            std::string_view variableName,
            std::source_location sourceLocation) override;

        void IsEsp32Pin(
            M30::Types::ETaskId taskId,
            uint8_t pin,
            std::string_view message,
            std::source_location sourceLocation) override;

        void IsNot0(
            M30::Types::ETaskId taskId,
            uint32_t real,
            std::string_view variableName,
            std::source_location sourceLocation) override;

        std::string ToString(
            uint32_t value) override;

        void Equals(
            M30::Types::ETaskId taskId,
            uint32_t real,
            uint32_t expected,
            std::string_view variableName,
            std::source_location sourceLocation) override;
        
        void Equals(
            M30::Types::ETaskId taskId,
            int real,
            int expected,
            std::string_view variableName,
            std::source_location sourceLocation) override;

        void NotEquals(
            M30::Types::ETaskId taskId,
            uint32_t real,
            uint32_t expected,
            std::string_view variableName,
            std::source_location sourceLocation) override;

        void IsBetween(
            M30::Types::ETaskId taskId,
            uint32_t value,
            uint32_t minValueIncluding,
            uint32_t maxValueExcluding,
            std::string_view message,
            std::source_location sourceLocation) override;

        void AreUnique(
            M30::Types::ETaskId taskId,
            std::span<uint8_t> span,
            std::string_view message,
            std::source_location sourceLocation) override;

        [[noreturn]] static void Halt();

    private:
        static constexpr std::string_view ASSERT = "ASSERT: ";

        M90::Log::ILog& _log;
    };
}
