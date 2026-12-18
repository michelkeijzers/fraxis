// @file IAssert.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/Types.hpp"
#include <string>
#include <source_location>
#include <span>

namespace M90::Log
{
    class ILog;
}

namespace M90::Assert
{
    class IAssert
    {
    public:
        virtual ~IAssert() = default;

        [[noreturn]] virtual void Fail(
            M30::Types::ETaskId taskId,
            std::string_view message = "",
            std::source_location sourceLocation = std::source_location::current()) = 0;

        virtual void IsTrue(
            M30::Types::ETaskId taskId,
            bool condition,
            std::string_view message = "",
            std::source_location sourceLocation = std::source_location::current()) = 0;

        virtual void IsFalse(
            M30::Types::ETaskId taskId,
            bool condition,
            std::string_view message = "",
            std::source_location sourceLocation = std::source_location::current()) = 0;

        virtual void IsNotNullptr(
            M30::Types::ETaskId taskId,
            void* pointer,
            std::string_view variableName = "",
            std::source_location sourceLocation = std::source_location::current()) = 0;

        virtual void IsNotNullptr(
            M30::Types::ETaskId taskId,
            const void* pointer,
            std::string_view variableName = "",
            std::source_location sourceLocation = std::source_location::current()) = 0;

        virtual void IsEsp32Pin(
            M30::Types::ETaskId taskId,
            uint8_t pin,
            std::string_view message = "",
            std::source_location sourceLocation = std::source_location::current()) = 0;

        virtual std::string ToString(
            uint32_t value) = 0;
        
        virtual void Equals(
            M30::Types::ETaskId taskId,
            uint32_t real,
            uint32_t expected,
            std::string_view variableName,
            std::source_location sourceLocation = std::source_location::current()) = 0;
       
        virtual void Equals(
            M30::Types::ETaskId taskId,
            int real,
            int expected,
            std::string_view variableName,
            std::source_location sourceLocation = std::source_location::current()) = 0;

        virtual void NotEquals(
            M30::Types::ETaskId taskId,
            uint32_t real,
            uint32_t expected,
            std::string_view variableName,
            std::source_location sourceLocation = std::source_location::current()) = 0;
       
        virtual void IsNot0(
            M30::Types::ETaskId taskId,
            uint32_t real,
            std::string_view variableName,
            std::source_location sourceLocation = std::source_location::current()) = 0;
        
        virtual void IsBetween(
            M30::Types::ETaskId taskId,
            uint32_t value,
            uint32_t minValueIncluding,
            uint32_t maxValueExcluding,
            std::string_view message = "",
            std::source_location sourceLocation = std::source_location::current()) = 0;
        
        virtual void AreUnique(
            M30::Types::ETaskId taskId,
            std::span<uint8_t> span,
            std::string_view message = "",
            std::source_location sourceLocation = std::source_location::current()) = 0;
    };
}
