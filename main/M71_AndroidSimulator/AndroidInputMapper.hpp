// @file AndroidInputMapper.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M72_SharedSimulator/SimulatorDimensions.hpp"
#include <cstdint>

namespace M70
{
    class SimulatorScreen;
}

namespace M70
{
    /// @brief Maps Android touch positions and key codes to simulator input.
    /// @details The view draws the simulator in SIMULATOR_WIDTH x
    /// SIMULATOR_HEIGHT coordinates, scaled to fit and centered. SetViewport
    /// must use the same fit rule as the Android renderer.
    class AndroidInputMapper
    {
    public:
        AndroidInputMapper();

        void SetViewport(
            int width,
            int height);

        bool MapTouch(
            int viewX,
            int viewY,
            uint16_t& simulatorX,
            uint16_t& simulatorY) const;

        void HandleKeyDown(
            int androidKeyCode,
            SimulatorScreen& screen) const;

        void HandleKeyUp(
            int androidKeyCode,
            SimulatorScreen& screen) const;

    private:
        void HandleKey(
            int androidKeyCode,
            bool state,
            SimulatorScreen& screen) const;

        float _scale;

        float _offsetX;

        float _offsetY;
    };
}
