#pragma once

#include "../../M00_System/DeviceSettings.hpp"
#include "../../M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "../../M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../M40_DomainModels/I2s/I2sDac/I2sDac.hpp"
#include "../../M40_DomainModels/I2s/I2sMicrophone/I2sMicrophone.hpp"
#include "../../M40_DomainModels/I2s/I2sMixer/I2sMixer.hpp"
#include <memory>

class DomainModelsContext
{
public:
    DomainModelsContext() = default;

    DomainModelsContext(
        const DomainModelsContext&) = default;
    
    DomainModelsContext& operator=(
        const DomainModelsContext&) = default;
    
    DomainModelsContext(
        DomainModelsContext&&) = default;

    DomainModelsContext& operator=(
        DomainModelsContext&&) = default;

    ~DomainModelsContext() = default;

    void SetLedStrips(
        std::unique_ptr<M40::LedStrips::LedStripsDomainModel> ledStrips);
        
    void SetMicroSdCard(
        std::unique_ptr<M40::SpiService::MicroSdCardDomainModel> microSdCard);
        
    void SetI2sDac(
        std::unique_ptr<M40::I2s::I2sDac> i2sDac);
        
    void SetI2sMicrophone(
        std::unique_ptr<M40::I2s::I2sMicrophone> i2sMicrophone);
        
    void SetI2sMixer(
        std::unique_ptr<M40::I2s::I2sMixer> i2sMixer);
        
    M40::LedStrips::LedStripsDomainModel& GetLedStrips();
    
    M40::SpiService::MicroSdCardDomainModel& GetMicroSdCard();
    
    M40::I2s::I2sDac& GetI2sDac();
    
    M40::I2s::I2sMicrophone& GetI2sMicrophone();

    M40::I2s::I2sMixer& GetI2sMixer();

private:
    std::unique_ptr<M40::LedStrips::LedStripsDomainModel> _ledStrips = nullptr;
    
    std::unique_ptr<M40::SpiService::MicroSdCardDomainModel> _microSdCard = nullptr;
    
    std::unique_ptr<M40::I2s::I2sDac> _i2sDac = nullptr;
    
    std::unique_ptr<M40::I2s::I2sMicrophone> _i2sMicrophone = nullptr;

    std::unique_ptr<M40::I2s::I2sMixer> _i2sMixer = nullptr;
};
