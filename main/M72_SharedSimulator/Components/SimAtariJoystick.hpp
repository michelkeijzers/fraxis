// @file SimAtariJoystick.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../ISimulatorMcp23017Injector.hpp"
#include "../ISimulatorMouseInput.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M90_Utilities/Math/BitUtilities.hpp"
#include <cstdint>

namespace M50::I2c
{
    class IMcp23017DeviceModel;
}

namespace M60::I2c
{
    class IMcp23017DeviceDriver;
}

namespace M70::Components
{
    class SimAtariJoystick : public ISimulatorMouseInput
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

        SimAtariJoystick(
            M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
            ISimulatorMcp23017Injector& mcp23017Injector,
            M30::Types::EJoystickId id,
            BitNumbers bitNumbers,
            uint16_t x,
            uint16_t y);

        ~SimAtariJoystick() override;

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
            ISimulatorCanvas& canvas) override;

        void TriggerSwitch(
            ESwitchBitNumber bitNumber,
            bool state);

    private:
        M50::I2c::IMcp23017DeviceModel& _mcp23017DeviceModel;

        ISimulatorMcp23017Injector& _mcp23017Injector;

        SimulatorColor BrushFor(
            bool active,
            bool hover) const;

        void DrawTriangle(
            ISimulatorCanvas& canvas,
            SimulatorColor color,
            const SimulatorPoint pts[3]) const;

        void DrawCircle(
            ISimulatorCanvas& canvas,
            SimulatorColor color) const;

        void SimulateBits();
        void UpdateHover(
            int mouseX,
            int mouseY);

        uint16_t D(
            uint16_t value) const;

        M30::Types::EJoystickId _id;

        BitNumbers _bitNumbers;

        int _x;

        int _y;

        bool _pressed;

        /// @brief Bitmask of ESwitch
        uint16_t _pressedSwitches;

        /// @brief Bitmask of ESwitch
        uint16_t _hoveredSwitches;

        M60::I2c::IMcp23017DeviceDriver* _deviceDriver;

        M90::Math::BitUtilities _bitUtilities;
    };
}
