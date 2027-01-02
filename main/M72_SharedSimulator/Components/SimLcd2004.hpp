// @file SimLcd2004.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../ISimulatorCanvas.hpp"
#include <cstdint>

namespace M50::I2c
{
    class ILcd2004DeviceModel;
}

namespace M70::Components
{
    class SimLcd2004
    {
    public:
        SimLcd2004(
            uint16_t x,
            uint16_t y);
        ~SimLcd2004();

        M50::I2c::ILcd2004DeviceModel& GetDeviceModel();

        void SetDeviceModel(
            M50::I2c::ILcd2004DeviceModel& deviceModel);

        void Update(
            ISimulatorCanvas& canvas);

    private:
        uint16_t D(
            uint16_t value) const;

        uint16_t _x;
        uint16_t _y;

        M50::I2c::ILcd2004DeviceModel* _deviceModel;
    };
}
