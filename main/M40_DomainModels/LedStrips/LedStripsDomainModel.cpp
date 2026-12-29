// @file LedStripsDomainModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "LedStripsDomainModel.hpp"
#include "../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../M90_Utilities/Algorithm/Algorithm.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"

namespace M40::LedStrips
{
    LedStripsDomainModel::LedStripsDomainModel(
        std::array<
            M50::Ws28xx::IWs28xxDeviceModel*,
            NUMBER_OF_LED_PANELS> ws28xxDeviceModels,
        M50::IDeviceModel& deviceModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::Algorithm::IAlgorithm& algorithm)
    :
        DomainModel(deviceModel, assert, log),
        _leds{},
        _orientation(M30::Types::ELedStripsOrientation::Horizontal),
        _ws28xxDeviceModels(ws28xxDeviceModels),
        _algorithm(algorithm)
    {
        M30::LedStrips::Color black(0, 0, 0);
        for (uint8_t ledStripIndex = 0; 
            ledStripIndex < LedStripsDomainModel::NUMBER_OF_LED_STRIPS; 
            ledStripIndex++)
        {
            for (uint8_t ledIndex = 0; 
                ledIndex < LedStripsDomainModel::NUMBER_OF_LEDS_PER_LED_STRIP; 
                ledIndex++)
            {
                _leds[ledIndex][ledStripIndex] = black;
            }
        }
    }

    M30::Types::ELedStripsOrientation LedStripsDomainModel::GetOrientation() const
    {
        return _orientation;
    }

    M50::Ws28xx::IWs28xxDeviceModel& LedStripsDomainModel::GetWs28xxDeviceModel(
        M30::Types::ELedPanelId panelId)
    {
        const uint8_t panelIndex = static_cast<uint8_t>(panelId);
        GetAssert().IsBetween(
            M30::Types::ETaskId::LedStripsTask,
            panelIndex,
            0,
            NUMBER_OF_LED_PANELS,
            "panelId");
        return *_ws28xxDeviceModels[panelIndex];
    }

    void LedStripsDomainModel::SetBrightness(
        uint8_t brightness)
    {
        for (M50::Ws28xx::IWs28xxDeviceModel* ws28xxDeviceModel :
            _ws28xxDeviceModels)
        {
            ws28xxDeviceModel->SetBrightness(brightness);
        }
    }

    void LedStripsDomainModel::SetPixel(
        M30::Types::ELedPanelId panelId,
        M30::LedStrips::Position position,
        M30::LedStrips::Color color)
    {
        if (panelId == M30::Types::ELedPanelId::Strips5x72)
        {
            const uint8_t x = position.GetX();
            const uint8_t y = position.GetY();
            SwapXyIfVertical(position);
            _leds[x][y] = color;
        }
        const uint16_t ledIndex = GetDeviceModelLedIndex(panelId, position);
        GetWs28xxDeviceModel(panelId).SetPixel(
            ledIndex, color.GetRed(), color.GetGreen(), color.GetBlue());
    }

    void LedStripsDomainModel::SetFrameReady(
        M30::Types::ELedPanelId panelId)
    {
        GetWs28xxDeviceModel(panelId).SetFrameReady();
    }

    void LedStripsDomainModel::SwapXyIfVertical(
        M30::LedStrips::Position& position) const
    {
        if (_orientation == M30::Types::ELedStripsOrientation::Vertical)
        {
            _algorithm.Swap(position.GetX(), position.GetY());
        }
    }

    /// @brief Calculates the device model led index for a panel.
    /// @details All panels use serpentine (zigzag) rows, with coordinate (0, 0)
    /// at the left bottom.
    ///
    /// The 5x72 strips (72x5), horizontal layout:
    ///
    ///      x :                            0   1   2   3   4   5      65  66  67  68  69  70  71   
    ///  y = 4 :  (start of led strip 5):  288 289 290 291 292 293 ... 353 354 355 356 357 358 359 (end of led strip   4)
    ///  y = 3 :  (end of led strip   3):  287 286 285 284 283 282 ... 222 221 220 219 218 217 216 (start of led strip 3)
    ///  y = 2 :  (start of led strip 2):  144 145 146 147 148 149 ... 209 210 211 212 213 214 215 (end of led strip   2)
    ///  y = 1 :  (end of led strip   1):  143 142 141 140 139 138 ...  78  77  76  75  74  73  72 (start of led strip 0)
    ///  y = 0 :  (start of led strip 0:     0   1   2   3   4   5 ...  65  66  67  68  69  70  71 (end of led strip   0)
    ///
    /// Both 16x16 matrices:
    ///  row y = 0: index   0 ..  15 from left to right
    ///  row y = 1: index  31 ..  16 from left to right (right to left in index order)
    ///  ...
    ///  row y = 15: index 255 .. 240 from left to right.
    ///
    /// The input position is expected to be in the panel layout (horizontal).
    uint16_t LedStripsDomainModel::GetDeviceModelLedIndex(
        M30::Types::ELedPanelId panelId,
        const M30::LedStrips::Position& position) const
    {
        const uint8_t x = position.GetX();
        const uint8_t y = position.GetY();
        if (panelId == M30::Types::ELedPanelId::Strips5x72)
        {
            return static_cast<uint16_t>(
                y * NUMBER_OF_LEDS_PER_LED_STRIP + ((y % 2 == 0)
                    ? x 
                    : (NUMBER_OF_LEDS_PER_LED_STRIP - 1 - x)));
        }
        return static_cast<uint16_t>(
            y * LED_MATRIX_SIZE + ((y % 2 == 0)
                ? x
                : (LED_MATRIX_SIZE - 1 - x)));
    }
}
