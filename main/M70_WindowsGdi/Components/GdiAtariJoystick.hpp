// @file GdiAtariJoystick.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../IGdiMouseInput.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M90_Utilities/Math/BitUtilities.hpp"
#include <cstdint>
#include <Windows.h>
#include <string>

namespace M50::I2c
{
    class IMcp23017DeviceModel;
}

namespace M60::I2c
{
    class IMcp23017DeviceDriver;
}

namespace M70
{
    class GdiScreen;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M70::Components
{
    class GdiAtariJoystick : public IGdiMouseInput
    {
    public:
        /// @brief: bit numbers in MCP
        struct BitNumbers
        {
            uint8_t Up;
            uint8_t Right;
            uint8_t Down;
            uint8_t Left;
            uint8_t Button;
        };

        /// @brief: bit numbers for internal usage (and TriggerSwitch)
        enum class ESwitchBitNumber
        {
            Up = 0,
            Right = 1,
            Down = 2,
            Left = 3,
            Button = 4,

            /// @brief Only used for keyboard support, unused 
            // NOSONAR TODO: check if can be removed
            None = 99
        };

        GdiAtariJoystick(
            M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
            M90::Assert::IAssert& assert,
            M70::GdiScreen& gdiScreen,
            M30::Types::EJoystickId id,
            BitNumbers bitNumbers,
            uint16_t x,
            uint16_t y);

        ~GdiAtariJoystick();

        M60::I2c::IMcp23017DeviceDriver& GetDeviceDriver();

        void SetDeviceDriver(
            M60::I2c::IMcp23017DeviceDriver& deviceDriver);

        bool HitTest(
            int x,
            int y) override;

        void OnMouseDown(
            int x,
            int y) override;

        void OnMouseMove(
            int x,
            int y) override;

        void OnMouseUp(
            int x,
            int y) override;

        void Update(
            HDC* hdc) override;

        void TriggerSwitch(
            ESwitchBitNumber bitNumber,
            bool state);

    private:
        M50::I2c::IMcp23017DeviceModel& _mcp23017DeviceModel;

        M90::Assert::IAssert& _assert;

        HBRUSH BrushFor(
            bool active,
            bool hover);

        void DrawTriangle(
            HBRUSH brush,
            const POINT pts[3]) const;

        void DrawCircle(
            HBRUSH brush) const;

        void SimulateBits();
        void UpdateHover(
            int mouseX,
            int mouseY);

        uint16_t D(
            uint16_t value) const;

        M70::GdiScreen& _gdiScreen;

        M30::Types::EJoystickId _id;

        BitNumbers _bitNumbers;

        int _x;

        int _y;

        bool _pressed;

        /// @brief Bitmask of ESwitch
        uint16_t _pressedSwitches;

        bool _hovered;

        /// @brief Bitmask of ESwitch
        uint16_t _hoveredSwitches;

        M60::I2c::IMcp23017DeviceDriver* _deviceDriver;

        HBRUSH _pressedBrush;
        
        HBRUSH _hoverBrush;
        
        HBRUSH _inactiveBrush;

        HPEN   _surroundingPen;
        
        HBRUSH _surroundingBrush;

        HDC* _hdc;

        M90::Math::BitUtilities _bitUtilities;
    };
}
