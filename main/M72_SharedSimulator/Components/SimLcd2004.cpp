// @file SimLcd2004.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SimLcd2004.hpp"
#include "../../M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include <algorithm>
#include <string_view>

namespace M70::Components
{
    const int LENGTH = 100;

    const int WIDTH = 40;

    SimLcd2004::SimLcd2004(
        uint16_t x,
        uint16_t y)
        :
        _x(x),
        _y(y),
        _deviceModel()
    {
    }

    SimLcd2004::~SimLcd2004() = default;

    M50::I2c::ILcd2004DeviceModel& SimLcd2004::GetDeviceModel()
    {
        return *_deviceModel;
    }

    void SimLcd2004::SetDeviceModel(
        M50::I2c::ILcd2004DeviceModel& deviceModel)
    {
        _deviceModel = &deviceModel;
    }

    uint16_t SimLcd2004::D(
        uint16_t value) const
    {
        return value * 2;
    }

    /// @brief Updates the simulator representation of the LCD 2004 display
    /// based on the current state of the Lcd2004DeviceModel.
    /// @details It is called typically 4 times per state change, because every
    /// loop, only one line is changed for reducing the time it takes for a full
    /// loop (as the LCD update is quite expensive).
    void SimLcd2004::Update(
        ISimulatorCanvas& canvas)
    {
        canvas.FillRect(
            _x,
            _y,
            _x + D(LENGTH),
            _y + D(WIDTH),
            MakeColor(0, 0, 0));

        const SimulatorColor backgroundColor =
            GetDeviceModel().IsBacklightEnabled()
                ? MakeColor(0, 96, 0)
                : MakeColor(8, 16, 8);

        canvas.FillRect(
            _x + D(2),
            _y + D(3),
            _x + D(LENGTH - 2),
            _y + D(WIDTH - 3),
            backgroundColor);

        if (!GetDeviceModel().IsDisplayEnabled())
        {
            return;
        }

        for (uint8_t lineIndex = 0; lineIndex < 4; ++lineIndex)
        {
            std::string_view lineContent = GetDeviceModel().GetLine(lineIndex);
            if (lineContent.size() > 20)
            {
                lineContent = lineContent.substr(0, 20);
            }
            canvas.DrawText(
                _x + D(3),
                _y + D(4 + lineIndex * 8),
                lineContent,
                ESimulatorFont::Monospace14Bold,
                MakeColor(0, 255, 0));
        }

        if (GetDeviceModel().IsCursorEnabled())
        {
            const uint8_t cursorRow = GetDeviceModel().GetCursorRow();
            const uint8_t cursorColumn = GetDeviceModel().GetCursorColumn();
            if (cursorRow < 4 && cursorColumn < 20)
            {
                const int characterWidth = canvas.MeasureTextWidth(
                    "M", ESimulatorFont::Monospace14Bold);
                const int left =
                    _x + D(3) + cursorColumn * characterWidth;
                const int top = _y + D(4 + cursorRow * 8);
                canvas.FillRect(
                    left,
                    top + D(7),
                    left + characterWidth - 1,
                    top + D(8),
                    MakeColor(0, 255, 0));
            }
        }
    }
}
