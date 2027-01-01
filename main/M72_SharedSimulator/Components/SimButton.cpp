// @file SimButton.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SimButton.hpp"
#include "../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../M60_DeviceDrivers/I2c/Mcp23017/IMcp23017DeviceDriver.hpp"
#include <string_view>

namespace M70::Components
{
    const int WIDTH = 20;
    const int HEIGHT = 20;

    SimButton::SimButton(
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
        ISimulatorMcp23017Injector& mcp23017Injector,
        std::string_view text,
        uint8_t bitNumber,
        int x,
        int y)
    :
        _mcp23017DeviceModel(mcp23017DeviceModel),
        _mcp23017Injector(mcp23017Injector),
        _text(text),
        _bitNumber(bitNumber),
        _x(x),
        _y(y),
        _pressed(false),
        _hovered(false),
        _deviceDriver(nullptr)
    {
        MarkDirty(); // NOSONAR: Always refresh
    }

    SimButton::~SimButton() = default;

    M60::I2c::IMcp23017DeviceDriver& SimButton::GetDeviceDriver()
    {
        return *_deviceDriver;
    }

    void SimButton::SetDeviceDriver(
        M60::I2c::IMcp23017DeviceDriver& deviceDriver)
    {
        _deviceDriver = &deviceDriver;
    }

    uint16_t SimButton::D(
        uint16_t value) const
    {
        return value * 2;
    }

    void SimButton::TriggerState(
        bool state)
    {
        _pressed = state;
        _hovered = state;
        SimulateBit(state);
        MarkDirty();
    }

    bool SimButton::HitTest(
        int x,
        int y)
    {
        return x >= _x && x <= _x + WIDTH &&
            y >= _y && y <= _y + HEIGHT;
    }

    void SimButton::OnMouseDown(
        int x,
        int y)
    {
        if (HitTest(x, y))
        {
            _pressed = true;
            _hovered = true;
            SimulateBit(true);
            MarkDirty();
        }
    }

    void SimButton::OnMouseMove(
        int x,
        int y)
    {
        _hovered = HitTest(x, y);
        if (_hovered)
        {
            _hovered = true;
            MarkDirty();
        }
        else if (_pressed)
        {
            _pressed = false;
            SimulateBit(false);
            MarkDirty();
        }
    }

    void SimButton::OnMouseUp(
        int,
        int)
    {
        if (_pressed)
        {
            _pressed = false;
            SimulateBit(false);
            MarkDirty();
        }
        MarkDirty();
    }

    void SimButton::SimulateBit(
        bool on)
    {
        uint16_t gpioStates = _mcp23017DeviceModel.GetGpioStates();
        gpioStates = static_cast<uint16_t>(
            _bitUtilities.SetBit(gpioStates, _bitNumber, !on)); // Active low
        _mcp23017Injector.InjectMcp23017GpioStates(gpioStates);
    }

    void SimButton::Update(
        ISimulatorCanvas& canvas)
    {
        SimulatorColor fillColor = MakeColor(150, 50, 50);
        if (_pressed)
        {
            fillColor = MakeColor(255, 50, 50);
        }
        else if (_hovered)
        {
            fillColor = MakeColor(200, 50, 50);
        }

        canvas.DrawRect(
            _x,
            _y,
            _x + WIDTH,
            _y + HEIGHT,
            fillColor,
            2,
            MakeColor(40, 40, 40));

        if (!_text.empty())
        {
            canvas.DrawCenteredText(
                _x + WIDTH + 5,
                _y,
                _x + WIDTH + 70,
                _y + HEIGHT,
                _text,
                ESimulatorFont::Monospace20Bold,
                MakeColor(200, 200, 200));
        }
    }
}
