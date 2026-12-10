#pragma once

#include "../../M00_System/DeviceSettings.hpp"
#include "../../M40_DomainModels/LedStrips/LedStrips.hpp"
#include "../../M40_DomainModels/Spi/MicroSdCard/MicroSdCard.hpp"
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
        std::unique_ptr<M40::LedStrips::LedStrips> ledStrips);
        
    void SetMicroSdCard(
        std::unique_ptr<M40::Spi::MicroSdCard> microSdCard);
        
    void SetI2sDac(
        std::unique_ptr<M40::I2s::I2sDac> i2sDac);
        
    void SetI2sMicrophone(
        std::unique_ptr<M40::I2s::I2sMicrophone> i2sMicrophone);
        
    void SetI2sMixer(
        std::unique_ptr<M40::I2s::I2sMixer> i2sMixer);
        
    M40::LedStrips::LedStrips& GetLedStrips();
    
    M40::Spi::MicroSdCard& GetMicroSdCard();
    
    M40::I2s::I2sDac& GetI2sDac();
    
    M40::I2s::I2sMicrophone& GetI2sMicrophone();

    M40::I2s::I2sMixer& GetI2sMixer();

private:
    std::unique_ptr<M40::LedStrips::LedStrips> _ledStrips = nullptr;
    
    std::unique_ptr<M40::Spi::MicroSdCard> _microSdCard = nullptr;
    
    std::unique_ptr<M40::I2s::I2sDac> _i2sDac = nullptr;
    
    std::unique_ptr<M40::I2s::I2sMicrophone> _i2sMicrophone = nullptr;

    std::unique_ptr<M40::I2s::I2sMixer> _i2sMixer = nullptr;
};
