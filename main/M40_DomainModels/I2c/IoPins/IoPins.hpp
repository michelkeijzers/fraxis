#pragma once

#include "../../DomainModel.hpp"
#include "../../../M00_System/DeviceSettings.hpp"
#include "../../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../../M30_Messages/Types.hpp"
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

    class IoPins : public DomainModel
    {
    public:
        using JoystickArray = 
            std::array<std::unique_ptr<Joystick>, DeviceSettings::MCP23017_NUMBER_OF_JOYSTICKS>;
        using LedArray = 
            std::array<std::unique_ptr<Led>, DeviceSettings::MCP23017_NUMBER_OF_LEDS>;

        IoPins(
            M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
            M50::IDeviceModel& deviceModel,
            JoystickArray& joysticks,
            LedArray& leds,
            std::unique_ptr<ISystemButton> systemButton,
            M90::Assert::IAssert & assert,
            M90::Log::ILog& log);

        IoPins(
            const IoPins &) = delete;

        IoPins &operator=(const IoPins &) = delete;

        IoPins(
            IoPins &&) = delete;

        IoPins &operator=(IoPins &&) = delete;

        ~IoPins() override;

        IJoystick& GetJoystick(
            Types::EJoystickId joystickId);
    
        ILed& GetLedById(
            Types::ELedId ledId);
    
        ISystemButton& GetSystemButton();

        void UpdateInputs();

        M50::I2c::IMcp23017DeviceModel& GetMcp23017DeviceModel();

    private:
        JoystickArray _joysticks;

        LedArray _leds;

        std::unique_ptr<ISystemButton> _systemButton;

        M50::I2c::IMcp23017DeviceModel& _mcp23017DeviceModel;
    };
}
