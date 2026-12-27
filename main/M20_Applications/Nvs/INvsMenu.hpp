// @file INvsMenu.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M20::Nvs
{
    /// @brief Used by ApplicationSelectionStates.
    class INvsMenu
    {
    public:
        ~INvsMenu() = default;

        [[nodiscard]] virtual uint16_t GetLastSelectedApplicationIndex() const = 0;

        virtual void SetLastSelectedApplicationIndex(
            uint16_t lastSelectedApplicationIndex) = 0;

        [[nodiscard]] virtual uint8_t GetLastSelectedViewModeIndex() const = 0;

        virtual void SetLastSelectedViewModeIndex(
            uint8_t lastSelectedViewModeIndex) = 0;

        [[nodiscard]] virtual uint8_t GetLastSelectedApplicationTypeIndex() const = 0;
        
        virtual void SetLastSelectedApplicationTypeIndex(
            uint8_t lastSelectedApplicationTypeIndex) = 0;

        [[nodiscard]] virtual uint8_t GetLastSelectedTagIndex() const = 0;

        virtual void SetLastSelectedTagIndex(
            uint8_t lastSelectedTagIndex) = 0;
    };
}
