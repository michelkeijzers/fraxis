// @file DiagnosticsLineParser.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M30_Messages/Types.hpp"
#include <cstdint>
#include <string>
#include <string_view>

namespace M78
{
    enum class EDiagnosticsLineKind : uint8_t
    {
        Empty,
        Console,
        Invalid,
        Text,
        TextContinuation,
        Stack,
        Memory,
        Queue,
        Application,
        Info
    };

    enum class EDiagnosticsParseError : uint8_t
    {
        None,
        UnknownType,
        BadCrc,
        BadFormat,
        BadNumber,
        OutOfRange
    };

    /// @brief One line from the PC diagnostics link, parsed from ASCII text.
    struct ParsedDiagnosticsLine
    {
        EDiagnosticsLineKind kind = EDiagnosticsLineKind::Empty;
        EDiagnosticsParseError error = EDiagnosticsParseError::None;

        std::string context;
        uint64_t timeMs = 0u;

        M30::Types::ELogLevel logLevel = M30::Types::ELogLevel::Info;
        uint32_t totalLength = 0u;
        std::string text;

        uint32_t freeBytes = 0u;

        uint32_t heapFree = 0u;
        uint32_t heapMinFree = 0u;
        uint32_t largestFreeBlock = 0u;

        std::string queueName;
        uint32_t filled = 0u;
        uint32_t capacity = 0u;
        uint32_t dropped = 0u;

        std::string appName;
        M30::Types::EApplicationState appState = M30::Types::EApplicationState::Idle;
        uint32_t timeInStateMs = 0u;

        std::string infoKey;
        std::string infoValue;
    };

    /// @brief Parses and validates one PC diagnostics link line.
    class DiagnosticsLineParser
    {
    public:
        /// @brief Computes the CRC-8 (polynomial 0x07, start value 0x00).
        static uint8_t ComputeCrc(std::string_view body);

        /// @brief Parses one line without the trailing newline.
        /// @details A trailing CR and LF are also accepted and removed.
        static ParsedDiagnosticsLine ParseLine(std::string_view line);

    private:
        DiagnosticsLineParser() = delete;
    };
}
