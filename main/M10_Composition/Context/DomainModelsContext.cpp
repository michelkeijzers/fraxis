#include "DomainModelsContext.hpp"

void DomainModelsContext::SetLcd2004(
    std::unique_ptr<M40::I2c::Lcd2004> lcd2004)
{
    _lcd2004 = std::move(lcd2004);
}
    
void DomainModelsContext::SetTm1637CentralPanel(
    std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637> tm1637CentralPanel)
{
    _tm1637CentralPanel = std::move(tm1637CentralPanel);
}

void DomainModelsContext::SetTm1637Player1(
    std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637> tm1637Player1)
{
    _tm1637Player1 = std::move(tm1637Player1);
}

void DomainModelsContext::SetTm1637Player2(
    std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637> tm1637Player2)
{
    _tm1637Player2 = std::move(tm1637Player2);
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

void DomainModelsContext::SetLedStrips(
    std::unique_ptr<M40::LedStrips::LedStrips> ledStrips)
{
    _ledStrips = std::move(ledStrips);
}

void DomainModelsContext::SetMicroSdCard(
    std::unique_ptr<M40::Spi::MicroSdCard> microSdCard)
{
    _microSdCard = std::move(microSdCard);
}

void DomainModelsContext::SetI2sDac(
    std::unique_ptr<M40::I2s::I2sDac> i2sDac)
{
    _i2sDac = std::move(i2sDac);
}

void DomainModelsContext::SetI2sMicrophone(
    std::unique_ptr<M40::I2s::I2sMicrophone> i2sMicrophone)
{
    _i2sMicrophone = std::move(i2sMicrophone);
}

void DomainModelsContext::SetI2sMixer(
    std::unique_ptr<M40::I2s::I2sMixer> i2sMixer)
{
    _i2sMixer = std::move(i2sMixer);
}

void DomainModelsContext::SetPassiveBuzzer(
    std::unique_ptr<M40::PassiveBuzzer::PassiveBuzzer> passiveBuzzer)
{
    _passiveBuzzer = std::move(passiveBuzzer);
}

void DomainModelsContext::SetDateTimeModel(
    std::unique_ptr<M40::I2c::DateTimeModel> dateTimeModel)
{
    _dateTimeModel = std::move(dateTimeModel);
}

M40::I2c::Lcd2004& DomainModelsContext::GetLcd2004()
{
    return *_lcd2004;
}

M40::SevenSegmentsDisplays::Tm1637& DomainModelsContext::GetTm1637CentralPanel()
{
    return *_tm1637CentralPanel;
}

M40::SevenSegmentsDisplays::Tm1637& DomainModelsContext::GetTm1637Player1()
{
    return *_tm1637Player1;
}

M40::SevenSegmentsDisplays::Tm1637& DomainModelsContext::GetTm1637Player2()
{
    return *_tm1637Player2;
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

M40::LedStrips::LedStrips& DomainModelsContext::GetLedStrips()
{
    return *_ledStrips; 
}

M40::Spi::MicroSdCard& DomainModelsContext::GetMicroSdCard()
{
    return *_microSdCard; 
}

M40::I2s::I2sDac& DomainModelsContext::GetI2sDac()
{
    return *_i2sDac;
}

M40::I2s::I2sMicrophone& DomainModelsContext::GetI2sMicrophone()
{
    return *_i2sMicrophone;
}

M40::I2s::I2sMixer& DomainModelsContext::GetI2sMixer()
{
    return *_i2sMixer;
}

M40::PassiveBuzzer::PassiveBuzzer& DomainModelsContext::GetPassiveBuzzer()
{
    return *_passiveBuzzer;
}

M40::I2c::DateTimeModel& DomainModelsContext::GetDateTimeModel()
{
    return *_dateTimeModel;
}
