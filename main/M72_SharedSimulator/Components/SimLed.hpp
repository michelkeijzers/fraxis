// @file SimLed.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../ISimulatorCanvas.hpp"
#include "../../M30_Messages/Types.hpp"
#include <cstdint>
#include <string>

namespace M50::I2c
{
    class IMcp23017DeviceModel;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M70::Components
{
    class SimLed
    {
    public:
        enum class EColor : uint8_t
        {
            Red,
            Green
        };

        SimLed(
            M90::Assert::IAssert& assert,
            std::string_view text,
            EColor color,
            uint8_t bitNumber,
            uint16_t x,
            uint16_t y);

        ~SimLed();

        M50::I2c::IMcp23017DeviceModel& GetDeviceModel();

        void SetDeviceModel(
            M50::I2c::IMcp23017DeviceModel& deviceModel);

        void Update(
            ISimulatorCanvas& canvas);

    private:
        M90::Assert::IAssert& _assert;

        SimulatorColor GetColor(
            bool on) const;

        std::string _text;

        EColor _color;

        uint8_t _bitNumber;

        uint16_t _x;

        uint16_t _y;

        M50::I2c::IMcp23017DeviceModel* _deviceModel;
    };
}
