// @file SimAtariJoystick.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SimAtariJoystick.hpp"
#include "../../M50_DeviceModels/I2c/Mcp23017/IMcp23017DeviceModel.hpp"
#include "../../M60_DeviceDrivers/I2c/Mcp23017/IMcp23017DeviceDriver.hpp"
#include <array>
#include <cstdlib>

namespace M70::Components
{
    /// @brief Width of one segment (i.e. arrow or button)
    const int WIDTH = 35;

    /// @brief Height of one segment (i.e. arrow or button)
    const int HEIGHT = 35;

    SimAtariJoystick::SimAtariJoystick(
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
        ISimulatorMcp23017Injector& mcp23017Injector,
        M30::Types::EJoystickId id,
        BitNumbers bitNumbers,
        uint16_t x,
        uint16_t y)
    :
        _mcp23017DeviceModel(mcp23017DeviceModel),
        _mcp23017Injector(mcp23017Injector),
        _id(id),
        _bitNumbers(bitNumbers),
        _x(x),
        _y(y),
        _pressed(false),
        _pressedSwitches(0),
        _hoveredSwitches(0),
        _deviceDriver(nullptr)
    {
    }

    SimAtariJoystick::~SimAtariJoystick() = default;

    M60::I2c::IMcp23017DeviceDriver& SimAtariJoystick::GetDeviceDriver()
    {
        return *_deviceDriver;
    }

    void SimAtariJoystick::SetDeviceDriver(
        M60::I2c::IMcp23017DeviceDriver& deviceDriver)
    {
        _deviceDriver = &deviceDriver;
    }

    uint16_t SimAtariJoystick::D(
        uint16_t value) const
    {
        return value * 2;
    }

    bool SimAtariJoystick::HitTest(
        int x,
        int y)
    {
        return
            x >= _x && x <= _x + D(WIDTH) * 3 &&
            y >= _y && y <= _y + D(HEIGHT) * 3;
    }

    void SimAtariJoystick::OnMouseDown(
        int x,
        int y)
    {
        if (HitTest(x, y))
        {
            int width = D(WIDTH);
            int height = D(HEIGHT);

            uint16_t newPressedSwitches = 0;

            int cx = _x + width * 3 / 2;
            int cy = _y + height * 3 / 2;
            int dx = x - cx;
            int dy = y - cy;

            // Button
            if ((std::abs(dx) < width / 2) && (std::abs(dy) < height / 2))
            {
                newPressedSwitches |= 1 << static_cast<uint8_t>(ESwitchBitNumber::Button);
            }

            // Directions
            if (dy < -height / 2)
            {
                newPressedSwitches |= 1 << static_cast<uint8_t>(ESwitchBitNumber::Up);
            }
            else if (dy > height / 2)
            {
                newPressedSwitches |= 1 << static_cast<uint8_t>(ESwitchBitNumber::Down);
            }

            if (dx < -width / 2)
            {
                newPressedSwitches |= 1 << static_cast<uint8_t>(ESwitchBitNumber::Left);
            }
            else if (dx > width / 2)
            {
                newPressedSwitches |= 1 << static_cast<uint8_t>(ESwitchBitNumber::Right);
            }

            if (newPressedSwitches != _pressedSwitches)
            {
                _pressedSwitches = newPressedSwitches;
                SimulateBits();
            }
            MarkDirty();
        }
    }

    void SimAtariJoystick::OnMouseMove(
        int x,
        int y)
    {
        UpdateHover(x, y);

        // Drag logic only when pressed
        if (_pressedSwitches == 0)
        {
            return;
        }
        if (!HitTest(x, y) && (_pressedSwitches != 0))
        {
            _pressedSwitches = 0;
            SimulateBits();
            MarkDirty();
            return;
        }

        int width = D(WIDTH);
        int height = D(HEIGHT);
        int cx = _x + D(WIDTH) * 3 / 2;
        int cy = _y + D(HEIGHT) * 3 / 2;

        int dx = x - cx;
        int dy = y - cy;

        uint16_t newPressedSwitches = 0;

        if ((std::abs(dx) < width / 2) && (std::abs(dy) < height / 2))
        {
            newPressedSwitches |= 1 << static_cast<std::uint8_t>(ESwitchBitNumber::Button); // NOSONAR: ESP32 prefers uint8_t
        }

        if (dy < -height / 2)
        {
            newPressedSwitches |= 1 << static_cast<std::uint8_t>(ESwitchBitNumber::Up); // NOSONAR: ESP32 prefers uint8_t
        }
        else if (dy > D(HEIGHT) / 2)
        {
            newPressedSwitches |= 1 << static_cast<std::uint8_t>(ESwitchBitNumber::Down); // NOSONAR: ESP32 prefers uint8_t
        }

        if (dx < -width / 2)
        {
            newPressedSwitches |= 1 << static_cast<uint8_t>(ESwitchBitNumber::Left); // NOSONAR: ESP32 prefers uint8_t
        }
        else if (dx > width / 2)
        {
            newPressedSwitches |=
                1 << (uint8_t)ESwitchBitNumber::Right; // NOSONAR: ESP32 prefers uint8_t
        }

        if (newPressedSwitches != _pressedSwitches)
        {
            _pressedSwitches = newPressedSwitches;
            SimulateBits();
            MarkDirty();
        }
    }

    void SimAtariJoystick::OnMouseUp(
        int /* x */,
        int /* y */)
    {
        if (_pressedSwitches != 0)
        {
            _pressedSwitches = 0;
            SimulateBits();
            MarkDirty();
        }
    }

    void SimAtariJoystick::TriggerSwitch(
        ESwitchBitNumber bitNumber,
        bool state)
    {
        if (state)
        {
            auto newPressedSwitches = (uint8_t)(1 << (uint8_t)bitNumber);
            if (newPressedSwitches != _pressedSwitches)
            {
                _pressedSwitches = newPressedSwitches;
                SimulateBits();
            }
        }
        else
        {
            _pressedSwitches = 0;
            SimulateBits();
        }
        MarkDirty();
    }

    void SimAtariJoystick::SimulateBits()
    {
        using namespace M90::Math;

        uint16_t gpioStates = _mcp23017DeviceModel.GetGpioStates();
        gpioStates = static_cast<uint16_t>(_bitUtilities.SetBit(
            gpioStates, _bitNumbers.Up,
            !(_pressedSwitches & (1 << static_cast<uint8_t>(ESwitchBitNumber::Up)))));
        gpioStates = static_cast<uint16_t>(_bitUtilities.SetBit(
            gpioStates, _bitNumbers.Right,
            !(_pressedSwitches & (1 << static_cast<uint8_t>(ESwitchBitNumber::Right)))));
        gpioStates = static_cast<uint16_t>(_bitUtilities.SetBit(
            gpioStates, _bitNumbers.Down,
            !(_pressedSwitches & (1 << static_cast<uint8_t>(ESwitchBitNumber::Down)))));
        gpioStates = static_cast<uint16_t>(_bitUtilities.SetBit(
            gpioStates, _bitNumbers.Left,
            !(_pressedSwitches & (1 << static_cast<uint8_t>(ESwitchBitNumber::Left)))));
        gpioStates = static_cast<uint16_t>(_bitUtilities.SetBit(
            gpioStates, _bitNumbers.Button,
            !(_pressedSwitches & (1 << static_cast<uint8_t>(ESwitchBitNumber::Button)))));

        _mcp23017Injector.InjectMcp23017GpioStates(gpioStates);
    }

    void SimAtariJoystick::Update(
        ISimulatorCanvas& canvas)
    {
        const int width = D(WIDTH);
        const int height = D(HEIGHT);

        // Draw surrounding circle.
        for (int line = 0; line < 4; line++)
        {
            // Draw horizontal lines.
            canvas.DrawLine(
                _x,
                _y + height * line,
                _x + width * 3,
                _y + height * line,
                2,
                MakeColor(140, 140, 140));
            // Draw vertical lines.
            canvas.DrawLine(
                _x + width * line,
                _y,
                _x + width * line,
                _y + height * 3,
                2,
                MakeColor(140, 140, 140));
        }

        using namespace M90::Math;
        const bool pressedUp =
            _bitUtilities.IsBitSet(_pressedSwitches, (uint8_t)ESwitchBitNumber::Up);
        const bool pressedRight =
            _bitUtilities.IsBitSet(_pressedSwitches, (uint8_t)ESwitchBitNumber::Right);
        const bool pressedDown =
            _bitUtilities.IsBitSet(_pressedSwitches, (uint8_t)ESwitchBitNumber::Down);
        const bool pressedLeft =
            _bitUtilities.IsBitSet(_pressedSwitches, (uint8_t)ESwitchBitNumber::Left);
        const bool pressedButton =
            _bitUtilities.IsBitSet(_pressedSwitches, (uint8_t)ESwitchBitNumber::Button);

        const std::array<SimulatorPoint, 3> pointsUp = { {
            SimulatorPoint{ _x + width * 3 / 2, _y }, // Upper point
            SimulatorPoint{ _x + width * 2, _y + height }, // Right point
            SimulatorPoint{ _x + width, _y + height } // Left point
        } };
        DrawTriangle(canvas, BrushFor(pressedUp,
            _bitUtilities.IsBitSet(_hoveredSwitches, (uint8_t)ESwitchBitNumber::Up)),
            pointsUp.data());

        const std::array<SimulatorPoint, 3> pointsDown = { {
            SimulatorPoint{ _x + width * 3 / 2, _y + height * 3 }, // Lower point
            SimulatorPoint{ _x + width * 2, _y + height * 2 }, // Right point
            SimulatorPoint{ _x + width, _y + height * 2 } // Left point
        } };
        DrawTriangle(canvas, BrushFor(pressedDown,
            _bitUtilities.IsBitSet(_hoveredSwitches, (uint8_t)ESwitchBitNumber::Down)),
            pointsDown.data());

        const std::array<SimulatorPoint, 3> pointsLeft = { {
            SimulatorPoint{ _x, _y + height * 3 / 2 }, // Left point
            SimulatorPoint{ _x + width, _y + height }, // Upper point
            SimulatorPoint{ _x + width, _y + height * 2 } // Lower point
        } };
        DrawTriangle(canvas, BrushFor(pressedLeft,
            _bitUtilities.IsBitSet(_hoveredSwitches, (uint8_t)ESwitchBitNumber::Left)),
            pointsLeft.data());

        const std::array<SimulatorPoint, 3> pointsRight = { {
            SimulatorPoint{ _x + width * 3, _y + height * 3 / 2 }, // Right point
            SimulatorPoint{ _x + width * 2, _y + height }, // Upper point
            SimulatorPoint{ _x + width * 2, _y + height * 2 } // Lower point
        } };
        DrawTriangle(canvas, BrushFor(pressedRight,
            _bitUtilities.IsBitSet(_hoveredSwitches, (uint8_t)ESwitchBitNumber::Right)),
            pointsRight.data());

        const bool isButtonHovered = _bitUtilities.IsBitSet(
            _hoveredSwitches, (uint8_t)ESwitchBitNumber::Button);
        DrawCircle(canvas, BrushFor(pressedButton, isButtonHovered));
    }

    SimulatorColor SimAtariJoystick::BrushFor(
        bool pressed,
        bool hover) const
    {
        if (pressed)
        {
            return MakeColor(0, 255, 0);
        }
        if (hover)
        {
            return MakeColor(0, 150, 0);
        }
        return MakeColor(140, 140, 140);
    }

    void SimAtariJoystick::DrawTriangle(
        ISimulatorCanvas& canvas,
        SimulatorColor color,
        const SimulatorPoint pts[3]) const
    {
        canvas.FillPolygon(pts, 3, color);
    }

    void SimAtariJoystick::DrawCircle(
        ISimulatorCanvas& canvas,
        SimulatorColor color) const
    {
        int width = D(WIDTH);
        int height = D(HEIGHT);

        canvas.FillEllipse(
            _x + width,
            _y + height,
            _x + width * 2,
            _y + height * 2,
            color);
    }

    void SimAtariJoystick::UpdateHover(
        int mouseX,
        int mouseY)
    {
        if (!HitTest(mouseX, mouseY))
        {
            _hoveredSwitches = 0;
            return;
        }
        int width = D(WIDTH);
        int height = D(HEIGHT);
        int cx = _x + width * 3 / 2;
        int cy = _y + height * 3 / 2;

        int dx = mouseX - cx;
        int dy = mouseY - cy;

        using namespace M90::Math;

        _hoveredSwitches = static_cast<uint16_t>(
            _bitUtilities.SetBit(
                _hoveredSwitches,
                (uint8_t)ESwitchBitNumber::Button,
                (std::abs(dx) < width / 2) && (std::abs(dy) < height / 2)));

        _hoveredSwitches = static_cast<uint16_t>(
            _bitUtilities.SetBit(
                _hoveredSwitches,
                (uint8_t)ESwitchBitNumber::Up,
                (dy < -height / 2)));

        _hoveredSwitches = static_cast<uint16_t>(
            _bitUtilities.SetBit(
                _hoveredSwitches,
                (uint8_t)ESwitchBitNumber::Down,
                (dy > height / 2)));

        _hoveredSwitches = static_cast<uint16_t>(
            _bitUtilities.SetBit(
                _hoveredSwitches,
                (uint8_t)ESwitchBitNumber::Left,
                (dx < -width / 2)));

        _hoveredSwitches = static_cast<uint16_t>(
            _bitUtilities.SetBit(
                _hoveredSwitches,
                (uint8_t)ESwitchBitNumber::Right,
                (dx > width / 2)));
    }
}
