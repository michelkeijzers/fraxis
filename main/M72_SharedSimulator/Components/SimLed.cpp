// @file SimLed.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SimLed.hpp"
#include "../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"

namespace M70::Components
{
    const int LENGTH = 10; // Per digit
    const int WIDTH = 20;

    SimLed::SimLed(
        M90::Assert::IAssert& assert,
        std::string_view text,
        EColor color,
        uint8_t bitNumber,
        uint16_t x,
        uint16_t y)
    :
        _assert(assert),
        _text(text),
        _color(color),
        _bitNumber(bitNumber),
        _x(x),
        _y(y),
        _deviceModel(nullptr)
    {
    }

    SimLed::~SimLed() = default;

    M50::I2c::IMcp23017DeviceModel& SimLed::GetDeviceModel()
    {
        return *_deviceModel;
    }

    void SimLed::SetDeviceModel(
        M50::I2c::IMcp23017DeviceModel& deviceModel)
    {
        _deviceModel = &deviceModel;
    }

    /// @brief Update LED.
    /// @details Do NOT check for model dirtyness, as the dirty flag gets reset
    /// before reaching this update.
    void SimLed::Update(
        ISimulatorCanvas& canvas)
    {
        // Sizes (tweak to taste)
        const int bezelRadius = 12;   // outer ring
        const int ledRadius = 9;      // inner LED

        // Outer bezel (dark ring)
        canvas.DrawEllipse(
            _x - bezelRadius,
            _y - bezelRadius,
            _x + bezelRadius,
            _y + bezelRadius,
            MakeColor(80, 80, 80),
            1,
            MakeColor(20, 20, 20));

        // LED lens
        const bool on =
            (GetDeviceModel().GetGpioStates() & (1 << _bitNumber)) != 0;
        canvas.DrawEllipse(
            _x - ledRadius,
            _y - ledRadius,
            _x + ledRadius,
            _y + ledRadius,
            GetColor(on),
            1,
            MakeColor(20, 20, 20));

        canvas.DrawText(
            _x + 15,
            _y - 12,
            _text,
            ESimulatorFont::SevenSegment24,
            MakeColor(200, 200, 200));
    }

    SimulatorColor SimLed::GetColor(
        bool on) const
    {
        if (!on)
        {
            return MakeColor(0, 0, 0);
        }

        switch (_color)
        {
        case EColor::Red:
            return MakeColor(255, 0, 0);

        case EColor::Green:
            return MakeColor(0, 255, 0);

        default:
            _assert.Fail(M30::Types::ETaskId::System, "Illegal color");
            return MakeColor(0, 0, 0);
        }
    }
}
