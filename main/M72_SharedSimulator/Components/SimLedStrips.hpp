// @file SimLedStrips.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../ISimulatorCanvas.hpp"
#include <array>
#include <cstdint>

namespace M50::Ws28xx
{
    class IWs28xxDeviceModel;
}

namespace M70::Components
{
    /// @brief Simulator LED strips class, also draws the two 16x16 LED matrices.
    /// @details To limit the number of colors, every RGB channel is quantized to
    /// one of the following values:
    /// Index:  0   1  2    3   4   5   6   7   8   9   10  11  12  13  14
    /// Value:  0   4  8   16  32  48  64  80  96  112 128 160 192 224 255
    class SimLedStrips
    {
    public:
        SimLedStrips(
            uint16_t x,
            uint16_t y,
            uint16_t matrixPlayer1X,
            uint16_t matrixPlayer1Y,
            uint16_t matrixPlayer2X,
            uint16_t matrixPlayer2Y);

        ~SimLedStrips();

        M50::Ws28xx::IWs28xxDeviceModel& GetDeviceModel();

        void SetDeviceModels(
            M50::Ws28xx::IWs28xxDeviceModel& deviceModel,
            M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer1DeviceModel,
            M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer2DeviceModel);

        void Update(
            ISimulatorCanvas& canvas);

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

        void DrawMatrix(
            ISimulatorCanvas& canvas,
            const Matrix& matrix);

        SimulatorColor FindColor(
            uint8_t red,
            uint8_t green,
            uint8_t blue) const;

        uint8_t Quantize(
            uint8_t colorValue) const;

        uint16_t _x;
        uint16_t _y;

        M50::Ws28xx::IWs28xxDeviceModel* _deviceModel;

        std::array<Matrix, 2> _matrices;
    };
}
