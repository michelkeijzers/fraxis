// @file SimButton.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../ISimulatorMcp23017Injector.hpp"
#include "../ISimulatorMouseInput.hpp"
#include "../../M90_Utilities/Math/BitUtilities.hpp"
#include <cstdint>
#include <string>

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
    class SimButton : public ISimulatorMouseInput
    {
    public:
        SimButton(
            M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
            ISimulatorMcp23017Injector& mcp23017Injector,
            std::string_view text,
            uint8_t bitNumber,
            int x,
            int y);

        ~SimButton() override;

        M60::I2c::IMcp23017DeviceDriver& GetDeviceDriver();

        void SetDeviceDriver(
            M60::I2c::IMcp23017DeviceDriver& deviceDriver);

        void TriggerState(
            bool state);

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

    private:
        M50::I2c::IMcp23017DeviceModel& _mcp23017DeviceModel;

        ISimulatorMcp23017Injector& _mcp23017Injector;

        void SimulateBit(
            bool on);

        uint16_t D(
            uint16_t value) const;

        std::string _text;

        uint8_t _bitNumber;

        int _x;
        int _y;

        bool _pressed;

        bool _hovered;

        M60::I2c::IMcp23017DeviceDriver* _deviceDriver;

        M90::Math::BitUtilities _bitUtilities;
    };
}
