// @file SimulatorFont.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M70
{
    /// @brief Fonts used by the simulator components.
    /// @details Every canvas backend maps these logical fonts to its own font
    /// resources.
    enum class ESimulatorFont : uint8_t
    {
        Default = 0,
        Monospace20Bold = 1,
        Monospace14Bold = 2,
        SevenSegment24 = 3,
        SevenSegment28Bold = 4
    };
}
