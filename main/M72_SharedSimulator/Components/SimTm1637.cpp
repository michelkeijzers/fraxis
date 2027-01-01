// @file SimTm1637.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SimTm1637.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/ITm1637DeviceModel.hpp"

namespace M70::Components
{
    const int LENGTH = 10; // Per digit
    const int WIDTH = 20;

    SimTm1637::SimTm1637(
        bool hasColon,
        uint16_t x,
        uint16_t y)
        :
        _hasColon(hasColon),
        _x(x),
        _y(y),
        _deviceModel()
    {
    }

    SimTm1637::~SimTm1637() = default;

    M50::SevenSegmentsDisplays::ITm1637DeviceModel& SimTm1637::GetDeviceModel()
    {
        return *_deviceModel;
    }

    // TODO: Check if Set can be removed/done by constructor
    void SimTm1637::SetDeviceModel(
        M50::SevenSegmentsDisplays::ITm1637DeviceModel& deviceModel)
    {
        _deviceModel = &deviceModel;
    }

    uint16_t SimTm1637::D(
        uint16_t value) const
    {
        return value * 2;
    }

    /// @brief Update Tm1637.
    /// @details Do NOT check for model dirtiness, as the dirty flag gets reset
    /// before reaching this update.
    void SimTm1637::Update(
        ISimulatorCanvas& canvas)
    {
        const int right = _x +
            D(LENGTH * (GetDeviceModel().GetNumberOfDigits() + 1) + 5);
        const int bottom = _y + D(WIDTH);

        canvas.FillRect(
            _x,
            _y,
            right,
            bottom,
            MakeColor(0, 0, 0));

        if (GetDeviceModel().IsEnabled() &&
            (GetDeviceModel().GetBrightness() > 0U))
        {
            std::string outputStr = GetStringRepresentation();
            const int textWidth = canvas.MeasureTextWidth(
                outputStr,
                ESimulatorFont::SevenSegment28Bold);
            canvas.DrawText(
                right - textWidth,
                _y + 5,
                outputStr,
                ESimulatorFont::SevenSegment28Bold,
                MakeColor(255, 0, 0));
        }
    }

    std::string SimTm1637::GetStringRepresentation()
    {
        std::string output = "";
        for (uint8_t index = 0; index < GetDeviceModel().GetNumberOfDigits(); index++)
        {
            char character = GetDeviceModel().GetCharacter(index);
            bool auxiliarySegment = GetDeviceModel().GetAuxiliarySegment(index);
            std::string auxiliaryCharacter = "";
            if (auxiliarySegment)
            {
                auxiliaryCharacter = _hasColon ? ":" : ".";
            }
            output = character + auxiliaryCharacter + output;
        }
        return output;
    }
}
