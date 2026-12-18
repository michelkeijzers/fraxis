// @file SystemButton.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "ISystemButton.hpp"
#include "../../../M90_Utilities/Dirty/Dirty.hpp"

namespace M50::I2c
{
    class IMcp23017DeviceModel;
}

namespace M40::I2c
{
    class SystemButton : public ISystemButton
    {
    public:
        explicit SystemButton(
            M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel);

        SystemButton(
            const SystemButton&) = default;
        
        SystemButton& operator=(
            const SystemButton&) = default;
        
        SystemButton(
            SystemButton&&) = default;
        
        SystemButton& operator=(
            SystemButton&&) = default;

        ~SystemButton() = default;

        void UpdateInput() override;
        
        bool GetState() const override;

        M90::Dirty::Dirty& GetStateDirty() override;

    private:
        M50::I2c::IMcp23017DeviceModel& _mcp23017DeviceModel;
        
        bool _state;
        
        M90::Dirty::Dirty _dirty;
    };
}
