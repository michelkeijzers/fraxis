// @file DiagnosticsCsvExporter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "DiagnosticsModel.hpp"

#include <string>

namespace M78
{
    /// @brief Converts the current session of a DiagnosticsModel to CSV text.
    /// @details The text has a header row and one row per record with the
    /// columns category, timeMs, name, metric, value, unit, level and text.
    /// Fields with a comma, quote or line break are quoted.
    class DiagnosticsCsvExporter
    {
    public:
        /// @brief Exports all facts, histories, logs and alerts of the model.
        /// @param model Model with the session to export.
        /// @return UTF-8 CSV text with CRLF line endings.
        static std::string Export(const DiagnosticsModel& model);
    };
}
