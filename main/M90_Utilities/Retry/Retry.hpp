// @file Retry.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../Log/ILog.hpp"
#include <cstdint>
#include <string_view>

namespace M90::Retry
{
    /// @brief Runs an operation up to maxAttempts times and logs one error on failure.
    /// @param log Optional log. A null log skips logging.
    /// @param taskId Task ID used for the error log.
    /// @param failureText Text logged when every attempt fails.
    /// @param maxAttempts Number of attempts. Values below 1 are treated as 1.
    /// @param operation Returns true on success and false on failure.
    template <typename Operation>
    bool Run(
        M90::Log::ILog* log,
        M30::Types::ETaskId taskId,
        std::string_view failureText,
        uint8_t maxAttempts,
        Operation&& operation)
    {
        const uint8_t attempts = (maxAttempts < 1U) ? 1U : maxAttempts;
        for (uint8_t attempt = 0; attempt < attempts; ++attempt)
        {
            if (operation(static_cast<uint8_t>(attempt + 1U)))
            {
                return true;
            }
        }

        if (log != nullptr)
        {
            log->Text(taskId, failureText, M30::Types::ELogLevel::Error);
        }
        return false;
    }
}
