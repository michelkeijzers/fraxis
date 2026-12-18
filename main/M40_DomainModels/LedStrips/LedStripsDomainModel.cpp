// @file LedStripsDomainModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "LedStripsDomainModel.hpp"
#include "../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../M90_Utilities/Algorithm/Algorithm.hpp"

namespace M40::LedStrips
{
    LedStripsDomainModel::LedStripsDomainModel(
        M50::Ws28xx::IWs28xxDeviceModel& ws28xxDeviceModel,
        M50::IDeviceModel& deviceModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::Algorithm::IAlgorithm& algorithm)
    :
        DomainModel(deviceModel, assert, log),
        _leds{},
        _orientation(M30::Types::ELedStripsOrientation::Horizontal),
        _ws28xxDeviceModel(ws28xxDeviceModel),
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

    M50::Ws28xx::IWs28xxDeviceModel& LedStripsDomainModel::GetWs28xxDeviceModel()
    {
        return _ws28xxDeviceModel;
    }

    void LedStripsDomainModel::SetBrightness(
        uint8_t brightness)
    {
        GetWs28xxDeviceModel().SetBrightness(brightness);
    }

    void LedStripsDomainModel::SetPixel(
        M30::LedStrips::Position position,
        M30::LedStrips::Color color)
    {
        uint8_t x = position.GetX();
        uint8_t y = position.GetY();
        SwapXyIfVertical(position);
        _leds[x][y] = color;
        uint16_t ledIndex = GetDeviceModelLedIndex(position);
        GetWs28xxDeviceModel().SetPixel(
            ledIndex, color.GetRed(), color.GetGreen(), color.GetBlue());
    }

    void LedStripsDomainModel::SetFrameReady()
    {
        GetWs28xxDeviceModel().SetFrameReady();
    }

    void LedStripsDomainModel::SwapXyIfVertical(
        M30::LedStrips::Position& position) const
    {
        if (_orientation == M30::Types::ELedStripsOrientation::Vertical)
        {
            _algorithm.Swap(position.GetX(), position.GetY());
        }
    }

    /// @brief Calculates the led strip index for the physical (single led strip). 
    /// @details For both the 5 led strips (domain model) and single led strip (device model), the left
    /// bottom coordinate is (0, 0).
    /// The input position is already expected to be in horizontal layout (72x5).
    /// The led strips are layout in the following way:
    ///
    ///      x :                            0   1   2   3   4   5      65  66  67  68  69  70  71   
    ///  y = 4 :  (start of led strip 5):  288 289 290 291 292 293 ... 353 354 355 356 357 358 359 (end of led strip   4)
    ///  y = 3 :  (end of led strip   3):  287 286 285 284 283 282 ... 222 221 220 219 218 217 216 (start of led strip 3)
    ///  y = 2 :  (start of led strip 2):  144 145 146 147 148 149 ... 209 210 211 212 213 214 215 (end of led strip   2)
    ///  y = 1 :  (end of led strip   1):  143 142 141 140 139 138 ...  78  77  76  75  74  73  72 (start of led strip 1)
    ///  y = 0 :  (start of led strip 0:     0   1   2   3   4   5 ...  65  66  67  68  69  70  71 (end of led strip   0)

    /// @return 
    uint16_t LedStripsDomainModel::GetDeviceModelLedIndex(
        M30::LedStrips::Position& position) const
    {
        uint8_t x = position.GetX();
        uint8_t y = position.GetY();
        return static_cast<uint16_t>(y * NUMBER_OF_LEDS_PER_LED_STRIP + ((y % 2 == 0)
            ? x 
            : (NUMBER_OF_LEDS_PER_LED_STRIP - 1 - x)));
    }
}
