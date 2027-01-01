// @file SimLedStrips.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SimLedStrips.hpp"
#include "../../M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "../../M50_DeviceModels/Ws28xx/IWs28xxDeviceModel.hpp"
#include <algorithm>

namespace M70::Components
{
    const int LENGTH = 500;
    const int WIDTH = 15; // Per led strip

    SimLedStrips::SimLedStrips(
        uint16_t x,
        uint16_t y,
        uint16_t matrixPlayer1X,
        uint16_t matrixPlayer1Y,
        uint16_t matrixPlayer2X,
        uint16_t matrixPlayer2Y)
        : _x(x),
        _y(y),
        _deviceModel(nullptr),
        _matrices
        {{
            Matrix{ matrixPlayer1X, matrixPlayer1Y, nullptr },
            Matrix{ matrixPlayer2X, matrixPlayer2Y, nullptr }
        }}
    {
    }

    SimLedStrips::~SimLedStrips() = default;

    M50::Ws28xx::IWs28xxDeviceModel& SimLedStrips::GetDeviceModel()
    {
        return *_deviceModel;
    }

    void SimLedStrips::SetDeviceModels(
        M50::Ws28xx::IWs28xxDeviceModel& deviceModel,
        M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer1DeviceModel,
        M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer2DeviceModel)
    {
        _deviceModel = &deviceModel;
        _matrices[0].deviceModel = &matrixPlayer1DeviceModel;
        _matrices[1].deviceModel = &matrixPlayer2DeviceModel;
    }

    uint16_t SimLedStrips::D(
        uint16_t value) const
    {
        return value * 2;
    }

    /// @brief Updates the LEDs with the leds according to the device model.
    /// Note although the convention that the left bottom led is coordinate (0, 0) it seems it starts
    /// from the left top.
    /// The reason is that the orientation is default vertical so the left side is the 'bottom', and
    /// then the left corner is coordinate (0, 0).
    void SimLedStrips::Update(
        ISimulatorCanvas& canvas)
    {
        // Draw the LED strips background
        for (
            uint16_t ledStripIndex = 0;
            ledStripIndex < M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LED_STRIPS;
            ledStripIndex++)
        {
            canvas.FillRect(
                _x - 5,
                _y + D(ledStripIndex * WIDTH),
                _x + D(LENGTH + 10),
                _y + D((ledStripIndex + 1) * WIDTH),
                MakeColor(64, 64, 64));
        }

        const uint16_t numberOfLedsPerLedStrip =
            M40::LedStrips::LedStripsDomainModel::NUMBER_OF_LEDS_PER_LED_STRIP;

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
            const SimulatorColor ledColor = FindColor(led.red, led.green, led.blue);

            // compute rect boundaries
            auto left = static_cast<uint16_t>(_x + D(ledPositionInStrip * 7));
            uint16_t top = _y + D(ledStripIndex * WIDTH); // NOSONAR: uint16_t is ok
            uint16_t right = _x + D((ledPositionInStrip + 1) * 7) - 2; // NOSONAR: uint16_t is ok
            uint16_t bottom = _y + D((ledStripIndex + 1) * WIDTH) - 2; // NOSONAR: uint16_t is ok

            // convert rect -> circle
            uint16_t cx = (left + right) / 2; // NOSONAR: uint16_t is ok
            uint16_t cy = (top + bottom) / 2; // NOSONAR: uint16_t is ok
            uint16_t radius = ((right - left) < (bottom - top)
                ? (right - left)
                : (bottom - top)) / 2;
            radius += 1;

            // draw circle
            canvas.FillEllipse(
                cx - radius,
                cy - radius,
                cx + radius,
                cy + radius,
                ledColor);
        }

        for (const Matrix& matrix : _matrices)
        {
            DrawMatrix(canvas, matrix);
        }
    }

    /// @brief Draws one 16x16 LED matrix.
    /// @details Row y = 0 is at the bottom. Each row is serpentine (zigzag).
    void SimLedStrips::DrawMatrix(
        ISimulatorCanvas& canvas,
        const Matrix& matrix)
    {
        if (matrix.deviceModel == nullptr)
        {
            return;
        }

        const int size = static_cast<int>(MATRIX_SIZE) *
            static_cast<int>(MATRIX_CELL_SIZE);
        canvas.FillRect(
            static_cast<int>(matrix.x) - 4,
            static_cast<int>(matrix.y) - 4,
            static_cast<int>(matrix.x) + size + 4,
            static_cast<int>(matrix.y) + size + 4,
            MakeColor(64, 64, 64));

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

            const SimulatorColor ledColor = FindColor(led.red, led.green, led.blue);

            const int left = static_cast<int>(matrix.x) +
                static_cast<int>(x) * static_cast<int>(MATRIX_CELL_SIZE);
            const int top = static_cast<int>(matrix.y) +
                static_cast<int>(y) * static_cast<int>(MATRIX_CELL_SIZE);
            canvas.FillEllipse(
                left + 1,
                top + 1,
                left + static_cast<int>(MATRIX_CELL_SIZE) - 1,
                top + static_cast<int>(MATRIX_CELL_SIZE) - 1,
                ledColor);
        }
    }

    SimulatorColor SimLedStrips::FindColor(
        uint8_t red,
        uint8_t green,
        uint8_t blue) const
    {
        // Quantize each channel to one of the 15 perceptual levels
        const uint8_t quantizedRed = Quantize(red);
        const uint8_t quantizedGreen = Quantize(green);
        const uint8_t quantizedBlue = Quantize(blue);

        return MakeColor(
            LEVELS[quantizedRed],
            LEVELS[quantizedGreen],
            LEVELS[quantizedBlue]);
    }

    uint8_t SimLedStrips::Quantize(
        uint8_t colorLevel) const
    {
        for (uint8_t colorIndex = 0; colorIndex < 15; colorIndex++)
        {
            if (colorLevel <= LEVELS[colorIndex])
            {
                return colorIndex;
            }
        }

        return 14; // last index
    }
}
