#include "DomainModelsContext.hpp"

void DomainModelsContext::SetLcd2004(
    std::unique_ptr<M40::I2c::Lcd2004> lcd2004)
{
    _lcd2004 = std::move(lcd2004);
}
    
void DomainModelsContext::SetJoysticks(
    M40::I2c::IoPins::JoystickArray& joysticks)
{
    _joysticks = std::move(joysticks);
}

void DomainModelsContext::SetLeds(
    M40::I2c::IoPins::LedArray& leds)
{
    _leds = std::move(leds);
}

void DomainModelsContext::SetSystemButton(
    std::unique_ptr<M40::I2c::SystemButton> systemButton)
{
    _systemButton = std::move(systemButton);
}

void DomainModelsContext::SetIoPins(
    std::unique_ptr<M40::I2c::IoPins> ioPins)
{
    _ioPins = std::move(ioPins);
}

void DomainModelsContext::SetMicroSdCard(
    std::unique_ptr<M40::Spi::MicroSdCard> microSdCard)
{
    _microSdCard = std::move(microSdCard);
}

void DomainModelsContext::SetDateTime(
    std::unique_ptr<M40::I2c::DateTime> dateTime)
{
    _dateTimeStamp = std::move(dateTime);
}

M40::I2c::Lcd2004& DomainModelsContext::GetLcd2004()
{
    return *_lcd2004;
}

M40::I2c::IoPins::JoystickArray& DomainModelsContext::GetJoysticks()
{
    return _joysticks;
}

M40::I2c::IoPins::LedArray& DomainModelsContext::GetLeds()
{
    return _leds;
}

M40::I2c::SystemButton& DomainModelsContext::GetSystemButton()
{
    return *_systemButton;
}


M40::I2c::IoPins& DomainModelsContext::GetIoPins()
{
    return *_ioPins; 
}

M40::Spi::MicroSdCard& DomainModelsContext::GetMicroSdCard()
{
    return *_microSdCard; 
}

M40::I2c::DateTime& DomainModelsContext::GetDateTime()
{
    return *_dateTimeStamp;
}
