// @file IIoPinsDomainModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../../M30_Messages/Types.hpp"

namespace M50
{
    class IDeviceModel;
}

namespace M50::I2c
{
    class IMcp23017DeviceModel;
}

namespace M40::I2c
{
    class IJoystick;
    class ILed;
    class ISystemButton;

    class IIoPinsDomainModel
    {
    public:
        virtual ~IIoPinsDomainModel() = default;

        virtual IJoystick& GetJoystick(
            M30::Types::EJoystickId joystickId);
    
        virtual ILed& GetLedById(
            M30::Types::ELedId ledId);
    
        virtual ISystemButton& GetSystemButton();

        virtual void UpdateInputs();

        virtual M50::I2c::IMcp23017DeviceModel& GetMcp23017DeviceModel();
    };
}
