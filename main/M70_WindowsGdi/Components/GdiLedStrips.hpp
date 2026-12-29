// @file GdiLedStrips.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>
#include <Windows.h>
#include <array>

namespace M50::Ws28xx
{
    class IWs28xxDeviceModel;
}

namespace M70::Components
{
    /// @brief: GDI Led strips class, also draws the two 16x16 LED matrices.
    /// @details: To prevent during an update (at 60 FPS typically) to create a SolidBrush for every 
    /// LED (360 time 60 = 21,600), a fixed set of brushes will be created.
    /// These brushes will have RGB values with one of the following values:
    /// Index:  0   1  2    3   4   5   6   7   8   9   10  11  12  13  14 
    /// Value:  0   4  8   16  32  48  64  80  96  112 128 160 192 224 255
    /// Diff:   0  +4 +4   +8 +16 +16 +16 +16 +16  +16 +16 +32 +32 +32 +31
    /// 
    /// This resuls in 15 (red) * 15 (green) * 15 (blue) =  3,375 brushes.
    /// The method FindBrush(red, green, blue) will be used to find the best matching brush.
    class GdiLedStrips
    {
    public:
        GdiLedStrips(
            uint16_t x,
            uint16_t y,
            uint16_t matrixPlayer1X,
            uint16_t matrixPlayer1Y,
            uint16_t matrixPlayer2X,
            uint16_t matrixPlayer2Y);

        ~GdiLedStrips();

        M50::Ws28xx::IWs28xxDeviceModel& GetDeviceModel();

        void SetDeviceModels(
            M50::Ws28xx::IWs28xxDeviceModel& deviceModel,
            M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer1DeviceModel,
            M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer2DeviceModel);

        void Update(
            HDC* hdc);

    private:
        struct Matrix
        {
            uint16_t x;
            uint16_t y;
            M50::Ws28xx::IWs28xxDeviceModel* deviceModel;
        };

        static constexpr uint8_t MATRIX_SIZE = 16; // leds per row/column

        static constexpr uint16_t MATRIX_CELL_SIZE = 12; // pixels per led

        static constexpr uint8_t LEVELS[15] = { // NOSONAR: No strings (?)
            0, 4, 8, 16, 32, 48, 64, 80, 96, 112, 128, 160, 192, 224, 255
        };

        uint16_t D(
            uint16_t value) const;

        void CreateBrushes();

        void DrawMatrix(
            HDC* hdc,
            const Matrix& matrix);

        HBRUSH& FindBrush(
            uint8_t red,
            uint8_t green,
            uint8_t blue);

        uint8_t Quantize(
            uint8_t colorValue) const;

        uint8_t BrushIndex(
            uint8_t redIndex,
            uint8_t greenIndex,
            uint8_t blueIndex) const;

        uint16_t _x;
        uint16_t _y;

        std::array<HBRUSH, 3375> _ledBrushes;

        HBRUSH _ledBackgroundBrush;

        M50::Ws28xx::IWs28xxDeviceModel* _deviceModel;

        std::array<Matrix, 2> _matrices;
    };
}
