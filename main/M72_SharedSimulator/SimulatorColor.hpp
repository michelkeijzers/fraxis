// @file SimulatorColor.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M70
{
    struct SimulatorColor
    {
        uint8_t red;
        uint8_t green;
        uint8_t blue;
    };

    constexpr SimulatorColor MakeColor(
        uint8_t red,
        uint8_t green,
        uint8_t blue)
    {
        return SimulatorColor{ red, green, blue };
    }
}
