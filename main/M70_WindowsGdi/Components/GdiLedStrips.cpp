// @file GdiLedStrips.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "GdiLedStrips.hpp"
#include "../../M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "../../M50_DeviceModels/Ws28xx/IWs28xxDeviceModel.hpp"
#include "../../M90_Utilities/Log/Log.hpp"
#include <Windows.h>
#include <algorithm>
#include <ranges>

namespace M70::Components
{
    const int LENGTH = 500;
    const int WIDTH = 15; // Per led strip

    GdiLedStrips::GdiLedStrips(
        uint16_t x,
        uint16_t y,
        uint16_t matrixPlayer1X,
        uint16_t matrixPlayer1Y,
        uint16_t matrixPlayer2X,
        uint16_t matrixPlayer2Y)
        : _x(x),
        _y(y),
        _ledBrushes{},
        _ledBackgroundBrush(nullptr),
        _deviceModel(nullptr),
        _matrices
        {{
            Matrix{ matrixPlayer1X, matrixPlayer1Y, nullptr },
            Matrix{ matrixPlayer2X, matrixPlayer2Y, nullptr }
        }}
    {
        _ledBackgroundBrush = CreateSolidBrush(RGB(64, 64, 64));
        CreateBrushes();
    }

    GdiLedStrips::~GdiLedStrips()
    {
        for (auto brush : _ledBrushes)
        {
            DeleteObject(brush);
        }

        DeleteObject(_ledBackgroundBrush);
    }

    M50::Ws28xx::IWs28xxDeviceModel& GdiLedStrips::GetDeviceModel()
    {
        return *_deviceModel;
    }

    void GdiLedStrips::SetDeviceModels(
        M50::Ws28xx::IWs28xxDeviceModel& deviceModel,
        M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer1DeviceModel,
        M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer2DeviceModel)
    {
        _deviceModel = &deviceModel;
        _matrices[0].deviceModel = &matrixPlayer1DeviceModel;
        _matrices[1].deviceModel = &matrixPlayer2DeviceModel;
    }

    void GdiLedStrips::CreateBrushes()
    {
        uint16_t brushIndex = 0;

        std::ranges::for_each(std::views::iota(0, 15), [&](int redIndex)
            {
                std::ranges::for_each(std::views::iota(0, 15), [&](int greenIndex)
                    {
                        std::ranges::for_each(std::views::iota(0, 15), [&](int blueIndex)
                            {
                                auto color = RGB(LEVELS[redIndex], LEVELS[greenIndex], LEVELS[blueIndex]);
                                _ledBrushes[brushIndex] = CreateSolidBrush(color);
                                brushIndex++;
                            });
                    });
            });
    }

    uint16_t GdiLedStrips::D(
        uint16_t value) const
    {
        return value * 2;
    }

    /// @brief Updates the LEDs with the leds according to the device model.
    /// Note although the convention that the left bottom led is coordinate (0, 0) it seems it starts 
    /// from the left top.
    /// The reason is that the orientation is default vertical so the left side is the 'bottom', and 
    /// then the left corner is coordinate (0, 0).
    /// @param hdc 
    void GdiLedStrips::Update(
        HDC* hdc)
    {
        // Draw the LED strips background
        for (
            uint16_t ledStripIndex = 0;
            ledStripIndex < M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LED_STRIPS;
            ledStripIndex++)
        {
            RECT rectMain{
                 _x - 5, _y + D(ledStripIndex * WIDTH),
                _x + D(LENGTH + 10), _y + D((ledStripIndex + 1) * WIDTH) };
            FillRect(*hdc,& rectMain, _ledBackgroundBrush);
        }

        const uint16_t numberOfLedsPerLedStrip = 
            M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LEDS_PER_LED_STRIP;

        /// @details: See class details.
        const auto* leds = GetDeviceModel().GetLeds();
        for (uint16_t ledIndex = 0; ledIndex < GetDeviceModel().GetNumberOfLeds(); ledIndex++)
        {
            auto led = leds[ledIndex];

            uint16_t ledStripIndex = ledIndex / numberOfLedsPerLedStrip;
            uint16_t ledPositionInStrip = ledIndex % numberOfLedsPerLedStrip;
            if (ledStripIndex % 2 == 1)
            {
                ledPositionInStrip = numberOfLedsPerLedStrip - 1 -
                    ledPositionInStrip; // Reverse the order for odd strips
            }
            HBRUSH& brushLed = FindBrush(led.red, led.green, led.blue);

            auto oldBrush = (HBRUSH)SelectObject(*hdc, brushLed);

            // compute rect boundaries
            auto left = static_cast<uint16_t>(_x + D(ledPositionInStrip * 7));
            uint16_t top = _y + D(ledStripIndex * WIDTH); // NOSONAR: uint16_t is ok
            uint16_t right = _x + D((ledPositionInStrip + 1) * 7) - 2; // NOSONAR: uint16_t is ok
            uint16_t bottom = _y + D((ledStripIndex + 1) * WIDTH) - 2; // NOSONAR: uint16_t is ok

            // convert rect → circle
            uint16_t cx = (left + right) / 2; // NOSONAR: uint16_t is ok
            uint16_t cy = (top + bottom) / 2; // NOSONAR: uint16_t is ok
            uint16_t radius = ((right - left) < (bottom - top)
                ? (right - left)
                : (bottom - top)) / 2;
            radius += 1;

            // draw circle
            Ellipse(*hdc, cx - radius, cy - radius, cx + radius, cy + radius);

            // cleanup
            SelectObject(*hdc, oldBrush);
        }

        for (const Matrix& matrix : _matrices)
        {
            DrawMatrix(hdc, matrix);
        }
    }

    /// @brief Draws one 16x16 LED matrix.
    /// @details Row y = 0 is at the bottom. Each row is serpentine (zigzag).
    void GdiLedStrips::DrawMatrix(
        HDC* hdc,
        const Matrix& matrix)
    {
        if (matrix.deviceModel == nullptr)
        {
            return;
        }

        const LONG size = static_cast<LONG>(MATRIX_SIZE) *
            static_cast<LONG>(MATRIX_CELL_SIZE);
        RECT background{
            static_cast<LONG>(matrix.x) - 4,
            static_cast<LONG>(matrix.y) - 4,
            static_cast<LONG>(matrix.x) + size + 4,
            static_cast<LONG>(matrix.y) + size + 4 };
        FillRect(*hdc, &background, _ledBackgroundBrush);

        const auto* leds = matrix.deviceModel->GetLeds();
        if (leds == nullptr)
        {
            return;
        }

        const uint16_t numberOfLeds = std::min<uint16_t>(
            matrix.deviceModel->GetNumberOfLeds(),
            static_cast<uint16_t>(MATRIX_SIZE) * MATRIX_SIZE);
        for (uint16_t ledIndex = 0; ledIndex < numberOfLeds; ledIndex++)
        {
            const uint8_t row = static_cast<uint8_t>(ledIndex / MATRIX_SIZE);
            const uint8_t positionInRow =
                static_cast<uint8_t>(ledIndex % MATRIX_SIZE);
            const uint8_t x = (row % 2 == 0)
                ? positionInRow
                : static_cast<uint8_t>(MATRIX_SIZE - 1 - positionInRow);
            const uint8_t y = static_cast<uint8_t>(MATRIX_SIZE - 1 - row);
            const auto& led = leds[ledIndex];

            HBRUSH& brushLed = FindBrush(led.red, led.green, led.blue);
            const auto oldBrush = (HBRUSH)SelectObject(*hdc, brushLed);

            const int left = static_cast<int>(matrix.x) +
                static_cast<int>(x) * static_cast<int>(MATRIX_CELL_SIZE);
            const int top = static_cast<int>(matrix.y) +
                static_cast<int>(y) * static_cast<int>(MATRIX_CELL_SIZE);
            Ellipse(
                *hdc,
                left + 1,
                top + 1,
                left + static_cast<int>(MATRIX_CELL_SIZE) - 1,
                top + static_cast<int>(MATRIX_CELL_SIZE) - 1);

            SelectObject(*hdc, oldBrush);
        }
    }

    HBRUSH& GdiLedStrips::FindBrush(uint8_t red, uint8_t green, uint8_t blue)
    {
        // Quantize each channel to one of the 15 perceptual levels
        uint8_t quantizedRed = Quantize(red);
        uint8_t quantizedGreen = Quantize(green);
        uint8_t quantizedBlue = Quantize(blue);

        // Convert quantized RGB to brush index
        int index = BrushIndex(quantizedRed, quantizedGreen, quantizedBlue);

        // Return reference to pre-created brush
        return _ledBrushes[index];
    }

    uint8_t GdiLedStrips::Quantize(uint8_t colorLevel) const
    {
        for (uint8_t colorIndex = 0; colorIndex < 15; colorIndex++)
            if (colorLevel <= LEVELS[colorIndex])
                return colorIndex;

        return 14; // last index
    }

    uint8_t GdiLedStrips::BrushIndex(
        uint8_t redIndex,
        uint8_t greenIndex,
        uint8_t blueIndex) const
    {
        return redIndex * 15 * 15 + greenIndex * 15 + blueIndex;
    }
}
