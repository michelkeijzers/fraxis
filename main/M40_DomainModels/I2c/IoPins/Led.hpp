// @file Led.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "ILed.hpp"
#include "../../../M30_Messages/Types.hpp"

namespace M50::I2c
{
    class IMcp23017DeviceModel;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M40::I2c
{
    class IoPinsDomainModel;

    class Led : public ILed
    {
    public:
        Led(
            M90::Assert::IAssert& assert,
            M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
            M30::Types::ELedId ledId);

        Led(
            const Led&) = delete;
    
        Led& operator=(
            const Led&) = delete;
    
        Led(
            Led&&) = delete;
    
        Led& operator=(
            Led&&) = delete;

        ~Led() override = default;

        void SetState(
            bool state) override;
    
        [[nodiscard]] bool GetState() const override;

    private:
        M90::Assert::IAssert& _assert;
    
        M50::I2c::IMcp23017DeviceModel& _mcp23017DeviceModel;
    
        M30::Types::ELedId _ledId;
    
        bool _state;
    };
}
