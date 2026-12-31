// @file DiagnosticsLineParser.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsLineParser.hpp"

#include <algorithm>
#include <limits>

namespace
{
    constexpr uint8_t CRC_POLYNOMIAL = 0x07u;
    constexpr size_t MIN_CONTEXT_LENGTH = 3u;
    constexpr size_t MAX_CONTEXT_LENGTH = 4u;
    constexpr size_t CRC_SUFFIX_LENGTH = 3u;
    constexpr size_t MAX_TIME_TEXT_LENGTH = 10u;
    constexpr size_t MAX_TEXT_LENGTH = 254u;
    constexpr size_t MAX_TEXT_PART_LENGTH = 64u;
    constexpr size_t MAX_QUEUE_NAME_LENGTH = 4u;
    constexpr size_t MAX_APP_NAME_LENGTH = 7u;
    constexpr size_t MAX_INFO_KEY_LENGTH = 15u;
    constexpr size_t MAX_INFO_VALUE_LENGTH = 64u;

    enum class ENumberStatus : uint8_t
    {
        Ok,
        Invalid,
        OutOfRange
    };

    bool IsPrintable(std::string_view text)
    {
        for (const char character : text)
        {
            const unsigned char value = static_cast<unsigned char>(character);
            if ((value < 0x20u) || (value > 0x7Eu))
            {
                return false;
            }
        }
        return true;
    }

    int HexValue(char value)
    {
        if ((value >= '0') && (value <= '9'))
        {
            return static_cast<int>(value - '0');
        }
        if ((value >= 'A') && (value <= 'F'))
        {
            return static_cast<int>(value - 'A') + 10;
        }
        if ((value >= 'a') && (value <= 'f'))
        {
            return static_cast<int>(value - 'a') + 10;
        }
        return -1;
    }

    bool IsKnownType(char type)
    {
        switch (type)
        {
        case 'T':
        case 'U':
        case 'K':
        case 'M':
        case 'Q':
        case 'S':
        case 'Y':
            return true;

        default:
            return false;
        }
    }

    ENumberStatus ParseUnsigned(
        std::string_view text,
        uint64_t maxValue,
        uint64_t& result)
    {
        if (text.empty())
        {
            return ENumberStatus::Invalid;
        }
        if ((text.size() > 1u) && (text[0] == '0'))
        {
            return ENumberStatus::Invalid;
        }

        uint64_t value = 0u;
        for (const char character : text)
        {
            if ((character < '0') || (character > '9'))
            {
                return ENumberStatus::Invalid;
            }
            const uint64_t digit = static_cast<uint64_t>(character - '0');
            if (value > ((std::numeric_limits<uint64_t>::max() - digit) / 10u))
            {
                return ENumberStatus::OutOfRange;
            }
            value = (value * 10u) + digit;
            if (value > maxValue)
            {
                return ENumberStatus::OutOfRange;
            }
        }

        result = value;
        return ENumberStatus::Ok;
    }

    M78::EDiagnosticsParseError ToParseError(ENumberStatus status)
    {
        return (status == ENumberStatus::OutOfRange)
            ? M78::EDiagnosticsParseError::OutOfRange
            : M78::EDiagnosticsParseError::BadNumber;
    }

    bool ParseLevel(char letter, M30::Types::ELogLevel& level)
    {
        using enum M30::Types::ELogLevel;
        switch (letter)
        {
        case 'D':
            level = Debug;
            return true;
        case 'I':
            level = Info;
            return true;
        case 'W':
            level = Warning;
            return true;
        case 'E':
            level = Error;
            return true;
        case 'C':
            level = Critical;
            return true;
        default:
            return false;
        }
    }

    bool ParseApplicationState(
        std::string_view text,
        M30::Types::EApplicationState& state)
    {
        using enum M30::Types::EApplicationState;
        if (text == "Idle")
        {
            state = Idle;
            return true;
        }
        if (text == "Running")
        {
            state = Running;
            return true;
        }
        if (text == "Paused")
        {
            state = Paused;
            return true;
        }
        return false;
    }

    bool SplitFixedFields(
        std::string_view text,
        std::string_view* fields,
        size_t count)
    {
        for (size_t index = 0u; index + 1u < count; ++index)
        {
            const size_t separator = text.find('|');
            if (separator == std::string_view::npos)
            {
                return false;
            }
            fields[index] = text.substr(0u, separator);
            text.remove_prefix(separator + 1u);
        }
        if (text.find('|') != std::string_view::npos)
        {
            return false;
        }
        fields[count - 1u] = text;
        return true;
    }

    bool SplitFieldsWithRemainder(
        std::string_view text,
        std::string_view* fields,
        size_t count)
    {
        for (size_t index = 0u; index + 1u < count; ++index)
        {
            const size_t separator = text.find('|');
            if (separator == std::string_view::npos)
            {
                return false;
            }
            fields[index] = text.substr(0u, separator);
            text.remove_prefix(separator + 1u);
        }
        fields[count - 1u] = text;
        return true;
    }
}

namespace M78
{
    uint8_t DiagnosticsLineParser::ComputeCrc(std::string_view body)
    {
        uint8_t crc = 0u;
        for (const char character : body)
        {
            crc ^= static_cast<uint8_t>(character);
            for (uint8_t bit = 0u; bit < 8u; ++bit)
            {
                const bool topBitSet = (crc & 0x80u) != 0u;
                crc = static_cast<uint8_t>(crc << 1u);
                if (topBitSet)
                {
                    crc = static_cast<uint8_t>(crc ^ CRC_POLYNOMIAL);
                }
            }
        }
        return crc;
    }

    ParsedDiagnosticsLine DiagnosticsLineParser::ParseLine(std::string_view line)
    {
        ParsedDiagnosticsLine result;
        while (!line.empty() &&
            ((line.back() == '\n') || (line.back() == '\r')))
        {
            line.remove_suffix(1u);
        }

        if (line.empty())
        {
            return result;
        }
        if (line.front() != '#')
        {
            result.kind = EDiagnosticsLineKind::Console;
            return result;
        }

        result.kind = EDiagnosticsLineKind::Invalid;

        if (line.size() < 2u)
        {
            result.error = EDiagnosticsParseError::BadFormat;
            return result;
        }
        const char type = line[1];
        if (!IsKnownType(type))
        {
            result.error = EDiagnosticsParseError::UnknownType;
            return result;
        }
        if (!IsPrintable(line))
        {
            result.error = EDiagnosticsParseError::BadFormat;
            return result;
        }
        if ((line.size() < 5u) ||
            (line[line.size() - CRC_SUFFIX_LENGTH] != '*'))
        {
            result.error = EDiagnosticsParseError::BadFormat;
            return result;
        }

        const int highNibble = HexValue(line[line.size() - 2u]);
        const int lowNibble = HexValue(line[line.size() - 1u]);
        if ((highNibble < 0) || (lowNibble < 0))
        {
            result.error = EDiagnosticsParseError::BadFormat;
            return result;
        }
        const uint8_t expectedCrc = static_cast<uint8_t>(
            (highNibble << 4) | lowNibble);
        const std::string_view body =
            line.substr(0u, line.size() - CRC_SUFFIX_LENGTH);
        if (ComputeCrc(body) != expectedCrc)
        {
            result.error = EDiagnosticsParseError::BadCrc;
            return result;
        }

        constexpr size_t CONTEXT_START = 3u;
        if ((body.size() <= CONTEXT_START) || (body[2] != '|'))
        {
            result.error = EDiagnosticsParseError::BadFormat;
            return result;
        }

        const size_t contextSeparator = body.find('|', CONTEXT_START);
        if (contextSeparator == std::string_view::npos)
        {
            result.error = EDiagnosticsParseError::BadFormat;
            return result;
        }
        const std::string_view context =
            body.substr(CONTEXT_START, contextSeparator - CONTEXT_START);
        if ((context.size() < MIN_CONTEXT_LENGTH) ||
            (context.size() > MAX_CONTEXT_LENGTH))
        {
            result.error = EDiagnosticsParseError::BadFormat;
            return result;
        }

        const size_t timeStart = contextSeparator + 1u;
        const size_t timeSeparator = body.find('|', timeStart);
        if (timeSeparator == std::string_view::npos)
        {
            result.error = EDiagnosticsParseError::BadFormat;
            return result;
        }
        const std::string_view timeText = body.substr(
            timeStart, timeSeparator - timeStart);
        if (timeText.size() > MAX_TIME_TEXT_LENGTH)
        {
            result.error = EDiagnosticsParseError::OutOfRange;
            return result;
        }

        uint64_t timeMs = 0u;
        const ENumberStatus timeStatus = ParseUnsigned(
            timeText, std::numeric_limits<uint64_t>::max(), timeMs);
        if (timeStatus != ENumberStatus::Ok)
        {
            result.error = ToParseError(timeStatus);
            return result;
        }

        result.context.assign(context);
        result.timeMs = timeMs;
        const std::string_view rest = body.substr(timeSeparator + 1u);

        switch (type)
        {
        case 'T':
        {
            std::string_view fields[3]{};
            if (!SplitFieldsWithRemainder(rest, fields, 3u))
            {
                result.error = EDiagnosticsParseError::BadFormat;
                return result;
            }
            M30::Types::ELogLevel level = M30::Types::ELogLevel::Info;
            if ((fields[0].size() != 1u) ||
                !ParseLevel(fields[0][0], level))
            {
                result.error = EDiagnosticsParseError::BadFormat;
                return result;
            }
            uint64_t totalLength = 0u;
            const ENumberStatus lengthStatus = ParseUnsigned(
                fields[1], MAX_TEXT_LENGTH, totalLength);
            if (lengthStatus != ENumberStatus::Ok)
            {
                result.error = ToParseError(lengthStatus);
                return result;
            }
            const size_t expectedPartLength = std::min(
                static_cast<size_t>(totalLength), MAX_TEXT_PART_LENGTH);
            if (fields[2].size() != expectedPartLength)
            {
                result.error = EDiagnosticsParseError::BadFormat;
                return result;
            }
            result.kind = EDiagnosticsLineKind::Text;
            result.logLevel = level;
            result.totalLength = static_cast<uint32_t>(totalLength);
            result.text.assign(fields[2]);
            result.error = EDiagnosticsParseError::None;
            return result;
        }

        case 'U':
        {
            if (rest.empty() || (rest.size() > MAX_TEXT_PART_LENGTH))
            {
                result.error = EDiagnosticsParseError::BadFormat;
                return result;
            }
            result.kind = EDiagnosticsLineKind::TextContinuation;
            result.text.assign(rest);
            result.error = EDiagnosticsParseError::None;
            return result;
        }

        case 'K':
        {
            uint64_t freeBytes = 0u;
            const ENumberStatus status = ParseUnsigned(
                rest, std::numeric_limits<uint32_t>::max(), freeBytes);
            if (status != ENumberStatus::Ok)
            {
                result.error = ToParseError(status);
                return result;
            }
            result.kind = EDiagnosticsLineKind::Stack;
            result.freeBytes = static_cast<uint32_t>(freeBytes);
            result.error = EDiagnosticsParseError::None;
            return result;
        }

        case 'M':
        {
            std::string_view fields[3]{};
            if (!SplitFixedFields(rest, fields, 3u))
            {
                result.error = EDiagnosticsParseError::BadFormat;
                return result;
            }
            uint64_t heapFree = 0u;
            uint64_t heapMinFree = 0u;
            uint64_t largestFreeBlock = 0u;
            ENumberStatus status = ParseUnsigned(
                fields[0], std::numeric_limits<uint32_t>::max(), heapFree);
            if (status == ENumberStatus::Ok)
            {
                status = ParseUnsigned(
                    fields[1], std::numeric_limits<uint32_t>::max(),
                    heapMinFree);
            }
            if (status == ENumberStatus::Ok)
            {
                status = ParseUnsigned(
                    fields[2], std::numeric_limits<uint32_t>::max(),
                    largestFreeBlock);
            }
            if (status != ENumberStatus::Ok)
            {
                result.error = ToParseError(status);
                return result;
            }
            result.kind = EDiagnosticsLineKind::Memory;
            result.heapFree = static_cast<uint32_t>(heapFree);
            result.heapMinFree = static_cast<uint32_t>(heapMinFree);
            result.largestFreeBlock =
                static_cast<uint32_t>(largestFreeBlock);
            result.error = EDiagnosticsParseError::None;
            return result;
        }

        case 'Q':
        {
            std::string_view fields[4]{};
            if (!SplitFixedFields(rest, fields, 4u))
            {
                result.error = EDiagnosticsParseError::BadFormat;
                return result;
            }
            if (fields[0].empty() ||
                (fields[0].size() > MAX_QUEUE_NAME_LENGTH))
            {
                result.error = EDiagnosticsParseError::BadFormat;
                return result;
            }
            uint64_t filled = 0u;
            uint64_t capacity = 0u;
            uint64_t dropped = 0u;
            ENumberStatus status = ParseUnsigned(
                fields[1], std::numeric_limits<uint16_t>::max(), filled);
            if (status == ENumberStatus::Ok)
            {
                status = ParseUnsigned(
                    fields[2], std::numeric_limits<uint16_t>::max(),
                    capacity);
            }
            if (status == ENumberStatus::Ok)
            {
                status = ParseUnsigned(
                    fields[3], std::numeric_limits<uint32_t>::max(), dropped);
            }
            if (status != ENumberStatus::Ok)
            {
                result.error = ToParseError(status);
                return result;
            }
            result.kind = EDiagnosticsLineKind::Queue;
            result.queueName.assign(fields[0]);
            result.filled = static_cast<uint32_t>(filled);
            result.capacity = static_cast<uint32_t>(capacity);
            result.dropped = static_cast<uint32_t>(dropped);
            result.error = EDiagnosticsParseError::None;
            return result;
        }

        case 'S':
        {
            std::string_view fields[3]{};
            if (!SplitFixedFields(rest, fields, 3u))
            {
                result.error = EDiagnosticsParseError::BadFormat;
                return result;
            }
            if (fields[0].empty() ||
                (fields[0].size() > MAX_APP_NAME_LENGTH))
            {
                result.error = EDiagnosticsParseError::BadFormat;
                return result;
            }
            M30::Types::EApplicationState state =
                M30::Types::EApplicationState::Idle;
            if (!ParseApplicationState(fields[1], state))
            {
                result.error = EDiagnosticsParseError::BadFormat;
                return result;
            }
            uint64_t timeInStateMs = 0u;
            const ENumberStatus status = ParseUnsigned(
                fields[2], std::numeric_limits<uint32_t>::max(),
                timeInStateMs);
            if (status != ENumberStatus::Ok)
            {
                result.error = ToParseError(status);
                return result;
            }
            result.kind = EDiagnosticsLineKind::Application;
            result.appName.assign(fields[0]);
            result.appState = state;
            result.timeInStateMs = static_cast<uint32_t>(timeInStateMs);
            result.error = EDiagnosticsParseError::None;
            return result;
        }

        case 'Y':
        {
            const size_t separator = rest.find('=');
            if (separator == std::string_view::npos)
            {
                result.error = EDiagnosticsParseError::BadFormat;
                return result;
            }
            const std::string_view key = rest.substr(0u, separator);
            const std::string_view value = rest.substr(separator + 1u);
            if (key.empty() || (key.size() > MAX_INFO_KEY_LENGTH) ||
                (key.find('|') != std::string_view::npos) ||
                (value.size() > MAX_INFO_VALUE_LENGTH))
            {
                result.error = EDiagnosticsParseError::BadFormat;
                return result;
            }
            result.kind = EDiagnosticsLineKind::Info;
            result.infoKey.assign(key);
            result.infoValue.assign(value);
            result.error = EDiagnosticsParseError::None;
            return result;
        }

        default:
            result.error = EDiagnosticsParseError::BadFormat;
            return result;
        }
    }
}
