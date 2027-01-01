// @file GdiCanvas.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#undef DrawText
#include "../M72_SharedSimulator/ISimulatorCanvas.hpp"
#include <Windows.h>
#undef DrawText
#include <array>
#include <cstdint>
#include <string_view>
#include <unordered_map>

namespace M70
{
    /// @brief Windows GDI backend for the simulator canvas.
    /// @details Draws into a memory device context. Fonts, brushes and pens are
    /// cached so components do not create GDI objects for every frame.
    class GdiCanvas : public ISimulatorCanvas
    {
    public:
        GdiCanvas();

        ~GdiCanvas() override;

        GdiCanvas(
            const GdiCanvas&) = delete;

        GdiCanvas& operator=(
            const GdiCanvas&) = delete;

        GdiCanvas(
            GdiCanvas&&) = delete;

        GdiCanvas& operator=(
            GdiCanvas&&) = delete;

        void Create(
            uint16_t width,
            uint16_t height);

        HDC GetMemoryDc() const;

        void FillRect(
            int left,
            int top,
            int right,
            int bottom,
            SimulatorColor color) override;

        void DrawRect(
            int left,
            int top,
            int right,
            int bottom,
            SimulatorColor fillColor,
            int borderThickness,
            SimulatorColor borderColor) override;

        void FillEllipse(
            int left,
            int top,
            int right,
            int bottom,
            SimulatorColor color) override;

        void DrawEllipse(
            int left,
            int top,
            int right,
            int bottom,
            SimulatorColor fillColor,
            int borderThickness,
            SimulatorColor borderColor) override;

        void FillPolygon(
            const SimulatorPoint* points,
            size_t pointCount,
            SimulatorColor color) override;

        void DrawLine(
            int x1,
            int y1,
            int x2,
            int y2,
            int thickness,
            SimulatorColor color) override;

        void DrawText(
            int x,
            int y,
            std::string_view text,
            ESimulatorFont font,
            SimulatorColor color) override;

        void DrawCenteredText(
            int left,
            int top,
            int right,
            int bottom,
            std::string_view text,
            ESimulatorFont font,
            SimulatorColor color) override;

        int MeasureTextWidth(
            std::string_view text,
            ESimulatorFont font) override;

    private:
        static constexpr size_t FONT_COUNT =
            static_cast<size_t>(ESimulatorFont::SevenSegment28Bold) + 1;

        static uint32_t ColorKey(
            SimulatorColor color);

        HBRUSH GetBrush(
            SimulatorColor color);

        HPEN GetPen(
            int thickness,
            SimulatorColor color);

        HFONT GetFont(
            ESimulatorFont font) const;

        HDC _memoryDc;

        HBITMAP _memoryBitmap;

        std::array<HFONT, FONT_COUNT> _fonts;

        std::unordered_map<uint32_t, HBRUSH> _brushes;

        std::unordered_map<uint64_t, HPEN> _pens;
    };
}
