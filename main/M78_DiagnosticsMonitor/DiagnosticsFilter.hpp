// @file DiagnosticsFilter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "DiagnosticsModel.hpp"

#include <cstdint>
#include <string>

namespace M78
{
    /// @brief Filter for log entries and alerts in the monitor window.
    /// @details Source and text are case-insensitive substrings. An empty
    /// field matches every value. Alerts use Warning and Error as levels.
    struct DiagnosticsFilter
    {
        enum class EMinimumLevel : uint8_t
        {
            All,
            Debug,
            Info,
            Warning,
            Error,
            Critical
        };

        EMinimumLevel minimumLevel = EMinimumLevel::All;
        std::string source;
        std::string text;

        /// @return True when no level, source or text filter is set.
        bool IsActive() const;

        /// @param log Log entry to test.
        /// @return True when the log entry passes all filters.
        bool MatchesLog(const LogEntry& log) const;

        /// @param alert Alert to test.
        /// @return True when the alert passes all filters.
        bool MatchesAlert(const Alert& alert) const;
    };
}
