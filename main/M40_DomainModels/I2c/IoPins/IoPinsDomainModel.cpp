// @file IoPinsDomainModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "IoPinsDomainModel.hpp"
#include "Joystick.hpp"
#include "Led.hpp" 
#include "SystemButton.hpp"
#include "../../../M30_Messages/Types.hpp"
#include "../../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include <cstdint>
#include <memory>

namespace M40::I2c
{
    IoPinsDomainModel::IoPinsDomainModel(
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
        M50::IDeviceModel& deviceModel,
        JoystickArray& joysticks,
        LedArray& leds,
        std::unique_ptr<ISystemButton> systemButton,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    :   
        DomainModel(deviceModel, assert, log),
        _joysticks(std::move(joysticks)),
        _leds(std::move(leds)),
        _systemButton(std::move(systemButton)),
        _mcp23017DeviceModel(mcp23017DeviceModel)
    {
        // No functionality required.
    }

    IoPinsDomainModel::~IoPinsDomainModel() = default;

    IJoystick& IoPinsDomainModel::GetJoystick(
        M30::Types::EJoystickId joystickId)
    {
        return *_joysticks[static_cast<std::size_t>(joystickId)];
    }

    ILed& IoPinsDomainModel::GetLedById(
        M30::Types::ELedId ledId)
    {
        return *_leds[static_cast<size_t>(ledId)];
    }

    ISystemButton& IoPinsDomainModel::GetSystemButton()
    {
        return *_systemButton;
    }

    PhysicalInputs& IoPinsDomainModel::GetPhysicalInputs()
    {
        return _physicalInputs;
    }

    void IoPinsDomainModel::UpdateInputs()
    {
        _physicalInputs.UpdateInputs(_mcp23017DeviceModel);
        _systemButton->UpdateInput();
        _joysticks[0]->UpdateInputs();
        _joysticks[1]->UpdateInputs();
    }

    M50::I2c::IMcp23017DeviceModel& IoPinsDomainModel::GetMcp23017DeviceModel()
    {
        return _mcp23017DeviceModel;
    }
}
