#include "IoPins.hpp"
#include "Joystick.hpp"
#include "Led.hpp" 
#include "SystemButton.hpp"
#include "../../../M30_Messages/Types.hpp"
#include "../../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include <cstdint>
#include <memory>

namespace M40::I2c
{
    IoPins::IoPins(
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

    IoPins::~IoPins() = default;

    IJoystick& IoPins::GetJoystick(
        Types::EJoystickId joystickId)
    {
        return *_joysticks[static_cast<std::size_t>(joystickId)];
    }

    ILed& IoPins::GetLedById(
        Types::ELedId ledId)
    {
        return *_leds[static_cast<size_t>(ledId)];
    }

    ISystemButton& IoPins::GetSystemButton()
    {
        return *_systemButton;
    }

    void IoPins::UpdateInputs()
    {
        _systemButton->UpdateInput();
        _joysticks[0]->UpdateInputs();
        _joysticks[1]->UpdateInputs();
    }

    M50::I2c::IMcp23017DeviceModel &IoPins::GetMcp23017DeviceModel()
    {
        return _mcp23017DeviceModel;
    }
}
