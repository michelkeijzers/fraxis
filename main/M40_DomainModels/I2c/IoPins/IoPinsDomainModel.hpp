// @file IoPinsDomainModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../DomainModel.hpp"
#include "../../../M00_System/DeviceSettings.hpp"
#include "../../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../../M30_Messages/Types.hpp"
#include "PhysicalInputs.hpp"
#include <memory>
#include <array>

namespace M50
{
    class IDeviceModel;

    namespace I2c
    {
        class IMcp23017DeviceModel;
    }
}

namespace M40::I2c
{
    class IJoystick;
    class Joystick;
    class ILed;
    class Led;
    class ISystemButton;

    class IoPinsDomainModel : public DomainModel
    {
    public:
        using JoystickArray = 
            std::array<std::unique_ptr<Joystick>, M00::DeviceSettings::MCP23017_NUMBER_OF_JOYSTICKS>;
        using LedArray = 
            std::array<std::unique_ptr<Led>, M00::DeviceSettings::MCP23017_NUMBER_OF_LEDS>;

        IoPinsDomainModel(
            M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
            M50::IDeviceModel& deviceModel,
            JoystickArray& joysticks,
            LedArray& leds,
            std::unique_ptr<ISystemButton> systemButton,
            M90::Assert::IAssert&  assert,
            M90::Log::ILog& log);

        IoPinsDomainModel(
            const IoPinsDomainModel& ) = delete;

        IoPinsDomainModel& operator=(const IoPinsDomainModel& ) = delete;

        IoPinsDomainModel(
            IoPinsDomainModel &&) = delete;

        IoPinsDomainModel& operator=(IoPinsDomainModel &&) = delete;

        ~IoPinsDomainModel() override;

        IJoystick& GetJoystick(
            M30::Types::EJoystickId joystickId);
    
        ILed& GetLedById(
            M30::Types::ELedId ledId);
    
        ISystemButton& GetSystemButton();

        PhysicalInputs& GetPhysicalInputs();

        void UpdateInputs();

        M50::I2c::IMcp23017DeviceModel& GetMcp23017DeviceModel();

    private:
        JoystickArray _joysticks;

        LedArray _leds;

        std::unique_ptr<ISystemButton> _systemButton;

        PhysicalInputs _physicalInputs;

        M50::I2c::IMcp23017DeviceModel& _mcp23017DeviceModel;
    };
}
