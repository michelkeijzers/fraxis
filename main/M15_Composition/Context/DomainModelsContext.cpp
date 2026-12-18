#include "DomainModelsContext.hpp"

void DomainModelsContext::SetLedStrips(
    std::unique_ptr<M40::LedStrips::LedStripsDomainModel> ledStrips)
{
    _ledStrips = std::move(ledStrips);
}

void DomainModelsContext::SetMicroSdCard(
    std::unique_ptr<M40::SpiService::MicroSdCardDomainModel> microSdCard)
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

M40::LedStrips::LedStripsDomainModel& DomainModelsContext::GetLedStrips()
{
    return *_ledStrips; 
}

M40::SpiService::MicroSdCardDomainModel& DomainModelsContext::GetMicroSdCard()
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
