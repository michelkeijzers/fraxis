// @file GdiSimulator.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M72_SharedSimulator/SimulatorDimensions.hpp"
#include <cstdint>

namespace M70
{
    constexpr int SIMULATOR_WINDOW_WIDTH = SIMULATOR_WIDTH;
    constexpr int SIMULATOR_WINDOW_HEIGHT = SIMULATOR_HEIGHT;

    constexpr uint32_t SIMULATOR_TIMER_ID = 1;
    constexpr uint32_t SIMULATOR_TIMER_INTERVAL_MS = 17;
}
