#pragma once

#include "IJoystick.hpp"
#include "../../../M90_Utilities/Dirty/Dirty.hpp"

namespace M50::I2c
{
class IMcp23017DeviceModel;
}

namespace M40::I2c
{
    class IoPinsDomainModel;

    class Joystick : public IJoystick
    {
    public:
        Joystick(
            M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel, 
            Types::EJoystickId joystickId);

        Joystick(
            const Joystick&) = default;

        Joystick& operator=(
            const Joystick&) = default;

        Joystick(
            Joystick&&) = default;
    
        Joystick& operator=(
            Joystick&&) = default;

        [[nodiscard]] Types::EJoystickId GetId() const override; 

        void UpdateInputs() override;
    
        [[nodiscard]] Types::EJoystickDirection GetDirection() const override;
    
        [[nodiscard]] bool GetButtonState() const override;

        [[nodiscard]] M90::Dirty::IDirty &GetButtonStateDirty() override;

        [[nodiscard]] M90::Dirty::IDirty &GetDirectionDirty() override;

    private:
        M50::I2c::IMcp23017DeviceModel& _mcp23017DeviceModel;

        Types::EJoystickId _id;
    
        bool _buttonState;

        M90::Dirty::Dirty _buttonStateDirty;
    
        Types::EJoystickDirection _direction;
    
        M90::Dirty::Dirty _directionDirty;

        void UpdateButtonState();
    
        void UpdateDirection();
    };
}
