// @file DiagnosticsMonitor.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

namespace M78
{
    /// @brief Placeholder for the PC diagnostics monitor application.
    class DiagnosticsMonitor
    {
    public:
        DiagnosticsMonitor() = default;

        DiagnosticsMonitor(
            const DiagnosticsMonitor&) = delete;

        DiagnosticsMonitor& operator=(
            const DiagnosticsMonitor&) = delete;

        DiagnosticsMonitor(
            DiagnosticsMonitor&&) = delete;

        DiagnosticsMonitor& operator=(
            DiagnosticsMonitor&&) = delete;

        virtual ~DiagnosticsMonitor() = default;
    };
}
