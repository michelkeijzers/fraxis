// @file GdiAtariJoystick.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "GdiAtariJoystick.hpp"
#include "../GdiScreen.hpp" 
#include "../../M50_DeviceModels/I2c/Mcp23017/IMcp23017DeviceModel.hpp"
#include "../../M60_DeviceDrivers/I2c/Mcp23017/IMcp23017DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/Mcp23017/Mcp23017DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/I2cDeviceDriver.hpp"
#include "../../M80_Services/I2cService/WindowsI2cService.hpp"
#include "../../M90_Utilities/Log/Log.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include "../../M90_Utilities/Math/BitUtilities.hpp"
#include "Windows.h"
#include <array>

namespace M70::Components
{
    /// @brief Width of one segment (i.e. arrow or button)
    const int WIDTH = 35;

    /// @brief Height of one segment (i.e. arrow or button)
    const int HEIGHT = 35;

    GdiAtariJoystick::GdiAtariJoystick(
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
        M90::Assert::IAssert& assert,
        M70::GdiScreen& gdiScreen,
        M30::Types::EJoystickId id,
        BitNumbers bitNumbers,
        uint16_t x,
        uint16_t y)
    :
        _mcp23017DeviceModel(mcp23017DeviceModel),
        _assert(assert),
        _gdiScreen(gdiScreen),
        _id(id),
        _bitNumbers(bitNumbers),
        _x(x),
        _y(y),
        _pressed(false),
        _pressedSwitches(0),
        _hovered(false),
        _hoveredSwitches(0),
        _hdc(nullptr),
        _deviceDriver(nullptr)
    {
        _pressedBrush = CreateSolidBrush(RGB(0, 255, 0));
        _hoverBrush = CreateSolidBrush(RGB(0, 150, 0));
        _inactiveBrush = CreateSolidBrush(RGB(140, 140, 140));
        _surroundingPen = CreatePen(PS_SOLID, 2, RGB(140, 140, 140));
        _surroundingBrush = CreateSolidBrush(RGB(0, 0, 0));
    }

    GdiAtariJoystick::~GdiAtariJoystick()
    {
        DeleteObject(_pressedBrush);
        DeleteObject(_hoverBrush);
        DeleteObject(_inactiveBrush);
        DeleteObject(_surroundingPen);
        DeleteObject(_surroundingBrush);
    }

    M60::I2c::IMcp23017DeviceDriver& GdiAtariJoystick::GetDeviceDriver()
    {
        return *_deviceDriver;
    }

    void GdiAtariJoystick::SetDeviceDriver(
        M60::I2c::IMcp23017DeviceDriver& deviceDriver)
    {
        _deviceDriver =& deviceDriver;
    }

    uint16_t GdiAtariJoystick::D(
        uint16_t value) const
    {
        return value * 2;
    }

    bool GdiAtariJoystick::HitTest(
        int x,
        int y)
    {
        return
            x >= _x && x <= _x + D(WIDTH) * 3 &&
            y >= _y && y <= _y + D(HEIGHT) * 3;
    }

    void GdiAtariJoystick::OnMouseDown(int x, int y)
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
            if ((abs(dx) < width / 2) && abs(dy) < height / 2)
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

    void GdiAtariJoystick::OnMouseMove(
        int x,
        int y)
    {
        UpdateHover(x, y);

        // Drag logic only when pressed
        if (_pressedSwitches == 0)
            return;
        else if (!HitTest(x, y) && (_pressedSwitches != 0))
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

        if ((abs(dx) < width / 2) && (abs(dy) < height / 2))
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

    void GdiAtariJoystick::OnMouseUp(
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

    void GdiAtariJoystick::TriggerSwitch(
        ESwitchBitNumber bitNumber,
        bool state)
    {
        _assert.IsBetween(M30::Types::ETaskId::System, (uint8_t)bitNumber, 0, 8, "bitNumber");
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

    void GdiAtariJoystick::SimulateBits()
    {
        using namespace M90::Math;

        uint16_t gpioStates = _mcp23017DeviceModel.GetGpioStates();
        gpioStates = static_cast<uint16_t>(_bitUtilities.SetBit(
            gpioStates, _bitNumbers.Up,
            !(_pressedSwitches&  (1 << static_cast<uint8_t>(ESwitchBitNumber::Up)))));
        gpioStates = static_cast<uint16_t>(_bitUtilities.SetBit(
            gpioStates, _bitNumbers.Right,
            !(_pressedSwitches&  (1 << static_cast<uint8_t>(ESwitchBitNumber::Right)))));
        gpioStates = static_cast<uint16_t>(_bitUtilities.SetBit(
            gpioStates, _bitNumbers.Down,
            !(_pressedSwitches&  (1 << static_cast<uint8_t>(ESwitchBitNumber::Down)))));
        gpioStates = static_cast<uint16_t>(_bitUtilities.SetBit(
            gpioStates, _bitNumbers.Left,
            !(_pressedSwitches&  (1 << static_cast<uint8_t>(ESwitchBitNumber::Left)))));
        gpioStates = static_cast<uint16_t>(_bitUtilities.SetBit(
            gpioStates, _bitNumbers.Button,
            !(_pressedSwitches&  (1 << static_cast<uint8_t>(ESwitchBitNumber::Button)))));

        M80::I2cService::II2cService& i2cService = GetDeviceDriver().GetI2cDeviceDriver().GetI2c();
        // NOLINTNEXTLINE(cppcoreguidelines-pro-type-static-cast-downcast)
        auto windowsI2cService = static_cast<M80::I2cService::WindowsI2cService*>(&i2cService);
        _assert.IsNotNullptr(M30::Types::ETaskId::System, windowsI2cService, "WindowsI2cService");

        windowsI2cService->SetMcp23017IntCapReturn(gpioStates);
        M60::I2c::Mcp23017DeviceDriver::SetInterruptTriggered();
    }

    void GdiAtariJoystick::Update(HDC* hdc)
    {
        _hdc = hdc;
        POINT p;
        GetCursorPos(&p);
        ScreenToClient(_gdiScreen.GetHwnd(),& p);

        const int width = D(WIDTH);
        const int height = D(HEIGHT);

        // Draw surrounding circle.
        auto oldPen = (HPEN)SelectObject(*hdc, _surroundingPen);
        auto oldBrush = (HBRUSH)SelectObject(*hdc, _surroundingBrush);
        for (int line = 0; line < 4; line++)
        {
            // Draw horizontal lines.
            MoveToEx(*_hdc, _x, _y + height * line, nullptr);
            LineTo(*_hdc, _x + width * 3, _y + height * line);
            // Draw vertical lines.
            MoveToEx(*_hdc, _x + width * line, _y, nullptr);
            LineTo(*_hdc, _x + width * line, _y + height * 3);
        }

        SelectObject(*_hdc, oldPen);
        SelectObject(*_hdc, oldBrush);

        // Hover update.
        UpdateHover(p.x, p.y);

        using namespace M90::Math;
        bool pressedUp =
            _bitUtilities.IsBitSet(_pressedSwitches, (uint8_t)ESwitchBitNumber::Up);
        bool pressedRight =
            _bitUtilities.IsBitSet(_pressedSwitches, (uint8_t)ESwitchBitNumber::Right);
        bool pressedDown =
            _bitUtilities.IsBitSet(_pressedSwitches, (uint8_t)ESwitchBitNumber::Down);
        bool pressedLeft =
            _bitUtilities.IsBitSet(_pressedSwitches, (uint8_t)ESwitchBitNumber::Left);
        bool pressedButton =
            _bitUtilities.IsBitSet(_pressedSwitches, (uint8_t)ESwitchBitNumber::Button);

        std::array<POINT, 3> pointsUp = { {
            POINT{ _x + width * 3 / 2, _y }, // Upper point
            POINT{ _x + width * 2, _y + height }, // Right point, 
            POINT{ _x + width, _y + height } // Left point
        } };
        DrawTriangle(BrushFor(pressedUp,
            _bitUtilities.IsBitSet(_hoveredSwitches, (uint8_t)ESwitchBitNumber::Up)),
            pointsUp.data());

        std::array<POINT, 3> pointsDown = { {
            POINT{ _x + width * 3 / 2, _y + height * 3 }, // Lower point
            POINT{ _x + width * 2, _y + height * 2 }, // Right point
            POINT{ _x + width, _y + height * 2 } // Left point
        } };
        DrawTriangle(BrushFor(pressedDown,
            _bitUtilities.IsBitSet(_hoveredSwitches, (uint8_t)ESwitchBitNumber::Down)),
            pointsDown.data());

        std::array<POINT, 3> pointsLeft = { {
            POINT{ _x, _y + height * 3 / 2 }, // Left point
            POINT{ _x + width, _y + height }, // Upper point
            POINT{ _x + width, _y + height * 2 } // Lower point
        } };
        DrawTriangle(BrushFor(pressedLeft,
            _bitUtilities.IsBitSet(_hoveredSwitches, (uint8_t)ESwitchBitNumber::Left)),
            pointsLeft.data());

        std::array<POINT, 3> pointsRight = { {
                POINT{ _x + width * 3, _y + height * 3 / 2 }, // Right point
                POINT{ _x + width * 2, _y + height }, // Upper point
                POINT{ _x + width * 2, _y + height * 2 }, // Lower point
        } };
        DrawTriangle(BrushFor(pressedRight,
            _bitUtilities.IsBitSet(_hoveredSwitches, (uint8_t)ESwitchBitNumber::Right)),
            pointsRight.data());

        bool isButtonHovered = _bitUtilities.IsBitSet(
            _hoveredSwitches, (uint8_t)ESwitchBitNumber::Button);
        DrawCircle(BrushFor(pressedButton, isButtonHovered));
    }

    HBRUSH GdiAtariJoystick::BrushFor(
        bool pressed,
        bool hover)
    {
        if (pressed) return _pressedBrush;
        if (hover)  return _hoverBrush;
        return _inactiveBrush;
    }

    void GdiAtariJoystick::DrawTriangle(
        HBRUSH brush,
        const POINT pts[3]) const
    {
        auto oldBrush = (HBRUSH)SelectObject(*_hdc, brush);
        Polygon(*_hdc, pts, 3);
        SelectObject(*_hdc, oldBrush);
    };

    void GdiAtariJoystick::DrawCircle(
        HBRUSH brush) const
    {
        int width = D(WIDTH);
        int height = D(HEIGHT);

        auto oldBrush = (HBRUSH)SelectObject(*_hdc, brush);
        Ellipse(*_hdc, _x + width, _y + height, _x + width * 2, _y + height * 2);
        SelectObject(*_hdc, oldBrush);
    }

    void GdiAtariJoystick::UpdateHover(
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
                (abs(dx) < width / 2) && (abs(dy) < height / 2)));
        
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
