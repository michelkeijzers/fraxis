// @file DiagnosticsFilter.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsFilter.hpp"

#include <string_view>

namespace
{
    char ToLowerAscii(char character)
    {
        if ((character >= 'A') && (character <= 'Z'))
        {
            return static_cast<char>(character - 'A' + 'a');
        }
        return character;
    }

    bool ContainsIgnoreCase(std::string_view value, std::string_view pattern)
    {
        if (pattern.empty())
        {
            return true;
        }
        if (pattern.size() > value.size())
        {
            return false;
        }
        for (size_t start = 0u; start <= (value.size() - pattern.size());
            ++start)
        {
            bool matches = true;
            for (size_t index = 0u; index < pattern.size(); ++index)
            {
                if (ToLowerAscii(value[start + index]) !=
                    ToLowerAscii(pattern[index]))
                {
                    matches = false;
                    break;
                }
            }
            if (matches)
            {
                return true;
            }
        }
        return false;
    }

    int LogLevelRank(M30::Types::ELogLevel level)
    {
        switch (level)
        {
        case M30::Types::ELogLevel::Debug:
            return 0;
        case M30::Types::ELogLevel::Info:
            return 1;
        case M30::Types::ELogLevel::Warning:
            return 2;
        case M30::Types::ELogLevel::Error:
            return 3;
        case M30::Types::ELogLevel::Critical:
            return 4;
        default:
            return 0;
        }
    }

    int AlertSeverityRank(M78::EAlertSeverity severity)
    {
        return (severity == M78::EAlertSeverity::Error) ? 3 : 2;
    }

    int MinimumRank(M78::DiagnosticsFilter::EMinimumLevel level)
    {
        using EMinimumLevel = M78::DiagnosticsFilter::EMinimumLevel;
        switch (level)
        {
        case EMinimumLevel::Debug:
            return 0;
        case EMinimumLevel::Info:
            return 1;
        case EMinimumLevel::Warning:
            return 2;
        case EMinimumLevel::Error:
            return 3;
        case EMinimumLevel::Critical:
            return 4;
        case EMinimumLevel::All:
        default:
            return -1;
        }
    }
}

namespace M78
{
    bool DiagnosticsFilter::IsActive() const
    {
        return (minimumLevel != EMinimumLevel::All) || !source.empty() ||
            !text.empty();
    }

    bool DiagnosticsFilter::MatchesLog(const LogEntry& log) const
    {
        if (LogLevelRank(log.level) < MinimumRank(minimumLevel))
        {
            return false;
        }
        if (!ContainsIgnoreCase(log.context, source))
        {
            return false;
        }
        return ContainsIgnoreCase(log.text, text);
    }

    bool DiagnosticsFilter::MatchesAlert(const Alert& alert) const
    {
        if (AlertSeverityRank(alert.severity) < MinimumRank(minimumLevel))
        {
            return false;
        }
        if (!ContainsIgnoreCase(alert.name, source))
        {
            return false;
        }
        return ContainsIgnoreCase(alert.message, text);
    }
}
