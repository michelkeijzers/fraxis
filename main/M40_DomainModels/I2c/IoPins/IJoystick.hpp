// @file IJoystick.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../../M30_Messages/Types.hpp"
#include "../../../M90_Utilities/Dirty/IDirty.hpp"

namespace M40::I2c
{
    class IoPinsDomainModel;

    class IJoystick
    {
    public:
        virtual ~IJoystick() = default;

        [[nodiscard]] virtual M30::Types::EJoystickId GetId() const = 0; 

        virtual void UpdateInputs() = 0;
    
        [[nodiscard]] virtual M30::Types::EJoystickDirection GetDirection() const = 0;
    
        [[nodiscard]] virtual bool GetButtonState() const = 0;

        [[nodiscard]] virtual M90::Dirty::IDirty& GetButtonStateDirty() = 0;

        [[nodiscard]] virtual M90::Dirty::IDirty& GetDirectionDirty() = 0;
    };
}
