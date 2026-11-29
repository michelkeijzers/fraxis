#include "DomainModelsContext.hpp"

void DomainModelsContext::Set( // NOSONAR S107: >= 7 parameters
    std::unique_ptr<M40::I2c::Lcd2004> lcd2004,
    std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637> tm1637CentralPanel,
    std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637> tm1637Player1,
    std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637> tm1637Player2,
    std::unique_ptr<M40::I2c::IoPins> ioPins, 
    std::unique_ptr<M40::LedStrips::LedStrips> ledStrips,
    std::unique_ptr<M40::Spi::MicroSdCard> microSdCard,
    std::unique_ptr<M40::I2s::I2sDac> i2sDac,
    std::unique_ptr<M40::I2s::I2sMicrophone> i2sMicrophone,
    std::unique_ptr<M40::I2s::I2sMixer> i2sMixer,
    std::unique_ptr<M40::PassiveBuzzer::PassiveBuzzer> passiveBuzzer)
{
    _lcd2004 = std::move(lcd2004);
    _tm1637CentralPanel = std::move(tm1637CentralPanel);
    _tm1637Player1 = std::move(tm1637Player1);
    _tm1637Player2 = std::move(tm1637Player2);
    _ioPins = std::move(ioPins);
    _ledStrips = std::move(ledStrips);
    _microSdCard = std::move(microSdCard);
    _i2sDac = std::move(i2sDac);
    _i2sMicrophone = std::move(i2sMicrophone);
    _i2sMixer = std::move(i2sMixer);
    _passiveBuzzer = std::move(passiveBuzzer);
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
