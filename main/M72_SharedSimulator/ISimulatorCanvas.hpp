// @file ISimulatorCanvas.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "SimulatorColor.hpp"
#include "SimulatorFont.hpp"
#include <cstddef>
#include <string_view>

namespace M70
{
    struct SimulatorPoint
    {
        int x;
        int y;
    };

    /// @brief Platform independent drawing interface for the simulator screen.
    /// @details Coordinates use the simulator scale (2 times the logical
    /// layout values). Rectangles and ellipses use left, top, right, bottom.
    class ISimulatorCanvas
    {
    public:
        virtual ~ISimulatorCanvas() = default;

        virtual void FillRect(
            int left,
            int top,
            int right,
            int bottom,
            SimulatorColor color) = 0;

        virtual void DrawRect(
            int left,
            int top,
            int right,
            int bottom,
            SimulatorColor fillColor,
            int borderThickness,
            SimulatorColor borderColor) = 0;

        virtual void FillEllipse(
            int left,
            int top,
            int right,
            int bottom,
            SimulatorColor color) = 0;

        virtual void DrawEllipse(
            int left,
            int top,
            int right,
            int bottom,
            SimulatorColor fillColor,
            int borderThickness,
            SimulatorColor borderColor) = 0;

        virtual void FillPolygon(
            const SimulatorPoint* points,
            size_t pointCount,
            SimulatorColor color) = 0;

        virtual void DrawLine(
            int x1,
            int y1,
            int x2,
            int y2,
            int thickness,
            SimulatorColor color) = 0;

        virtual void DrawText(
            int x,
            int y,
            std::string_view text,
            ESimulatorFont font,
            SimulatorColor color) = 0;

        virtual void DrawCenteredText(
            int left,
            int top,
            int right,
            int bottom,
            std::string_view text,
            ESimulatorFont font,
            SimulatorColor color) = 0;

        virtual int MeasureTextWidth(
            std::string_view text,
            ESimulatorFont font) = 0;
    };
}
