// @file GdiCanvas.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "GdiCanvas.hpp"
#include <vector>

namespace M70
{
    GdiCanvas::GdiCanvas()
    :
        _memoryDc(nullptr),
        _memoryBitmap(nullptr),
        _fonts{},
        _brushes(),
        _pens()
    {
        _fonts.fill(nullptr);
        _fonts[static_cast<size_t>(ESimulatorFont::Default)] =
            static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
        _fonts[static_cast<size_t>(ESimulatorFont::Monospace20Bold)] =
            CreateFontW(
                20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, ANSI_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                FIXED_PITCH | FF_MODERN, L"Consolas");
        _fonts[static_cast<size_t>(ESimulatorFont::Monospace14Bold)] =
            CreateFontW(
                14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, ANSI_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                FIXED_PITCH | FF_MODERN, L"Consolas");
        _fonts[static_cast<size_t>(ESimulatorFont::SevenSegment24)] =
            CreateFontA(
                24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, ANSI_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                DEFAULT_PITCH | FF_DONTCARE, "DSEG7 Classic Mono");
        _fonts[static_cast<size_t>(ESimulatorFont::SevenSegment28Bold)] =
            CreateFontW(
                28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, ANSI_CHARSET,
                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                FIXED_PITCH | FF_MODERN, L"DSEG7 CLASSIC");
    }

    GdiCanvas::~GdiCanvas()
    {
        for (auto& entry : _brushes)
        {
            DeleteObject(entry.second);
        }
        _brushes.clear();

        for (auto& entry : _pens)
        {
            DeleteObject(entry.second);
        }
        _pens.clear();

        const HFONT stockFont =
            static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
        for (HFONT font : _fonts)
        {
            if ((font != nullptr) && (font != stockFont))
            {
                DeleteObject(font);
            }
        }

        if (_memoryDc != nullptr)
        {
            DeleteDC(_memoryDc);
            _memoryDc = nullptr;
        }
        if (_memoryBitmap != nullptr)
        {
            DeleteObject(_memoryBitmap);
            _memoryBitmap = nullptr;
        }
    }

    void GdiCanvas::Create(
        uint16_t width,
        uint16_t height)
    {
        if (_memoryDc != nullptr)
        {
            DeleteDC(_memoryDc);
            _memoryDc = nullptr;
        }
        if (_memoryBitmap != nullptr)
        {
            DeleteObject(_memoryBitmap);
            _memoryBitmap = nullptr;
        }

        HDC screenDc = GetDC(nullptr);
        _memoryDc = CreateCompatibleDC(screenDc);
        _memoryBitmap = CreateCompatibleBitmap(
            screenDc, static_cast<int>(width), static_cast<int>(height));
        SelectObject(_memoryDc, _memoryBitmap);
        ReleaseDC(nullptr, screenDc);
    }

    HDC GdiCanvas::GetMemoryDc() const
    {
        return _memoryDc;
    }

    uint32_t GdiCanvas::ColorKey(
        SimulatorColor color)
    {
        return (static_cast<uint32_t>(color.red) << 16) |
            (static_cast<uint32_t>(color.green) << 8) |
            static_cast<uint32_t>(color.blue);
    }

    HBRUSH GdiCanvas::GetBrush(
        SimulatorColor color)
    {
        const uint32_t key = ColorKey(color);
        const auto found = _brushes.find(key);
        if (found != _brushes.end())
        {
            return found->second;
        }
        const HBRUSH brush = CreateSolidBrush(
            RGB(color.red, color.green, color.blue));
        _brushes.emplace(key, brush);
        return brush;
    }

    HPEN GdiCanvas::GetPen(
        int thickness,
        SimulatorColor color)
    {
        const int penThickness = (thickness > 0) ? thickness : 1;
        const uint64_t key =
            static_cast<uint64_t>(ColorKey(color)) |
            (static_cast<uint64_t>(static_cast<uint32_t>(penThickness)) << 24);
        const auto found = _pens.find(key);
        if (found != _pens.end())
        {
            return found->second;
        }
        const HPEN pen = CreatePen(
            PS_SOLID, penThickness, RGB(color.red, color.green, color.blue));
        _pens.emplace(key, pen);
        return pen;
    }

    HFONT GdiCanvas::GetFont(
        ESimulatorFont font) const
    {
        const size_t index = static_cast<size_t>(font);
        if ((index < _fonts.size()) && (_fonts[index] != nullptr))
        {
            return _fonts[index];
        }
        return static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    }

    void GdiCanvas::FillRect(
        int left,
        int top,
        int right,
        int bottom,
        SimulatorColor color)
    {
        RECT rect{ left, top, right, bottom };
        ::FillRect(_memoryDc, &rect, GetBrush(color));
    }

    void GdiCanvas::DrawRect(
        int left,
        int top,
        int right,
        int bottom,
        SimulatorColor fillColor,
        int borderThickness,
        SimulatorColor borderColor)
    {
        const HBRUSH brush = GetBrush(fillColor);
        const HPEN pen = GetPen(borderThickness, borderColor);
        const auto oldBrush = SelectObject(_memoryDc, brush);
        const auto oldPen = SelectObject(_memoryDc, pen);
        Rectangle(_memoryDc, left, top, right, bottom);
        SelectObject(_memoryDc, oldBrush);
        SelectObject(_memoryDc, oldPen);
    }

    void GdiCanvas::FillEllipse(
        int left,
        int top,
        int right,
        int bottom,
        SimulatorColor color)
    {
        const HBRUSH brush = GetBrush(color);
        const auto oldBrush = SelectObject(_memoryDc, brush);
        const auto oldPen = SelectObject(
            _memoryDc, GetStockObject(NULL_PEN));
        Ellipse(_memoryDc, left, top, right, bottom);
        SelectObject(_memoryDc, oldBrush);
        SelectObject(_memoryDc, oldPen);
    }

    void GdiCanvas::DrawEllipse(
        int left,
        int top,
        int right,
        int bottom,
        SimulatorColor fillColor,
        int borderThickness,
        SimulatorColor borderColor)
    {
        const HBRUSH brush = GetBrush(fillColor);
        const HGDIOBJ pen = (borderThickness > 0)
            ? static_cast<HGDIOBJ>(GetPen(borderThickness, borderColor))
            : GetStockObject(NULL_PEN);
        const auto oldBrush = SelectObject(_memoryDc, brush);
        const auto oldPen = SelectObject(_memoryDc, pen);
        Ellipse(_memoryDc, left, top, right, bottom);
        SelectObject(_memoryDc, oldBrush);
        SelectObject(_memoryDc, oldPen);
    }

    void GdiCanvas::FillPolygon(
        const SimulatorPoint* points,
        size_t pointCount,
        SimulatorColor color)
    {
        if ((points == nullptr) || (pointCount == 0))
        {
            return;
        }
        std::vector<POINT> gdiPoints;
        gdiPoints.reserve(pointCount);
        for (size_t index = 0; index < pointCount; ++index)
        {
            gdiPoints.push_back(POINT{ points[index].x, points[index].y });
        }

        const HBRUSH brush = GetBrush(color);
        const auto oldBrush = SelectObject(_memoryDc, brush);
        const auto oldPen = SelectObject(
            _memoryDc, GetStockObject(NULL_PEN));
        Polygon(
            _memoryDc,
            gdiPoints.data(),
            static_cast<int>(gdiPoints.size()));
        SelectObject(_memoryDc, oldBrush);
        SelectObject(_memoryDc, oldPen);
    }

    void GdiCanvas::DrawLine(
        int x1,
        int y1,
        int x2,
        int y2,
        int thickness,
        SimulatorColor color)
    {
        const HPEN pen = GetPen(thickness, color);
        const auto oldPen = SelectObject(_memoryDc, pen);
        MoveToEx(_memoryDc, x1, y1, nullptr);
        LineTo(_memoryDc, x2, y2);
        SelectObject(_memoryDc, oldPen);
    }

    void GdiCanvas::DrawText(
        int x,
        int y,
        std::string_view text,
        ESimulatorFont font,
        SimulatorColor color)
    {
        if (text.empty())
        {
            return;
        }
        const auto oldFont = SelectObject(_memoryDc, GetFont(font));
        SetBkMode(_memoryDc, TRANSPARENT);
        SetTextColor(_memoryDc, RGB(color.red, color.green, color.blue));
        TextOutA(
            _memoryDc,
            x,
            y,
            text.data(),
            static_cast<int>(text.size()));
        SelectObject(_memoryDc, oldFont);
    }

    void GdiCanvas::DrawCenteredText(
        int left,
        int top,
        int right,
        int bottom,
        std::string_view text,
        ESimulatorFont font,
        SimulatorColor color)
    {
        if (text.empty())
        {
            return;
        }
        RECT rect{ left, top, right, bottom };
        const auto oldFont = SelectObject(_memoryDc, GetFont(font));
        SetBkMode(_memoryDc, TRANSPARENT);
        SetTextColor(_memoryDc, RGB(color.red, color.green, color.blue));
        ::DrawTextA(
            _memoryDc,
            text.data(),
            static_cast<int>(text.size()),
            &rect,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        SelectObject(_memoryDc, oldFont);
    }

    int GdiCanvas::MeasureTextWidth(
        std::string_view text,
        ESimulatorFont font)
    {
        if (text.empty())
        {
            return 0;
        }
        SIZE size{};
        const auto oldFont = SelectObject(_memoryDc, GetFont(font));
        GetTextExtentPoint32A(
            _memoryDc,
            text.data(),
            static_cast<int>(text.size()),
            &size);
        SelectObject(_memoryDc, oldFont);
        return size.cx;
    }
}
