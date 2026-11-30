#pragma once

#include "../../M00_System/DeviceSettings.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004.hpp"
#include "../../M40_DomainModels/SevenSegmentsDisplays/Tm1637.hpp"
#include "../../M40_DomainModels/I2c/IoPins/Joystick.hpp"
#include "../../M40_DomainModels/I2c/IoPins/Led.hpp"
#include "../../M40_DomainModels/I2c/IoPins/SystemButton.hpp"
#include "../../M40_DomainModels/I2c/IoPins/IoPins.hpp"
#include "../../M40_DomainModels/LedStrips/LedStrips.hpp"
#include "../../M40_DomainModels/Spi/MicroSdCard/MicroSdCard.hpp"
#include "../../M40_DomainModels/I2s/I2sDac/I2sDac.hpp"
#include "../../M40_DomainModels/I2s/I2sMicrophone/I2sMicrophone.hpp"
#include "../../M40_DomainModels/I2s/I2sMixer/I2sMixer.hpp"
#include "../../M40_DomainModels/PassiveBuzzer/PassiveBuzzer.hpp"
#include <memory>

namespace M40::I2c
{
    class ILed;
}

class DomainModelsContext
{
public:
    DomainModelsContext() = default;

    DomainModelsContext(
        const DomainModelsContext&) = delete;
    
    DomainModelsContext& operator=(
        const DomainModelsContext&) = delete;
    
    DomainModelsContext(
        DomainModelsContext&&) = default;

    DomainModelsContext& operator=(
        DomainModelsContext&&) = default;

    ~DomainModelsContext() = default;

    void SetLcd2004(
        std::unique_ptr<M40::I2c::Lcd2004> lcd2004);

    void SetTm1637CentralPanel(
        std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637> tm1637CentralPanel);
        
    void SetTm1637Player1(
        std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637> tm1637Player1);
        
    void SetTm1637Player2(
        std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637> tm1637Player2);

    void SetJoysticks(
        std::array<
            std::unique_ptr<M40::I2c::Joystick>,
            DeviceSettings::MCP23017_NUMBER_OF_JOYSTICKS> joysticks);

    void SetLeds(
        std::array<
            std::unique_ptr<M40::I2c::Led>,
            DeviceSettings::MCP23017_NUMBER_OF_LEDS> leds);

    void SetSystemButton(
        std::unique_ptr<M40::I2c::ISystemButton> systemButton);

    void SetIoPins(
        std::unique_ptr<M40::I2c::IoPins> ioPins);
        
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
        
    void SetPassiveBuzzer(
        std::unique_ptr<M40::PassiveBuzzer::PassiveBuzzer> passiveBuzzer);

    M40::I2c::Lcd2004& GetLcd2004();
    
    M40::SevenSegmentsDisplays::Tm1637& GetTm1637CentralPanel();
    
    M40::SevenSegmentsDisplays::Tm1637& GetTm1637Player1();
    
    M40::SevenSegmentsDisplays::Tm1637& GetTm1637Player2();
    
    M40::I2c::IJoystick& GetJoystick(
        Types::EJoystickId joystickId);

    M40::I2c::ILed& GetLed(
        Types::ELedId ledId);

    void SetSystemButton();

    M40::I2c::IoPins &GetIoPins();

    M40::LedStrips::LedStrips& GetLedStrips();
    
    M40::Spi::MicroSdCard& GetMicroSdCard();
    
    M40::I2s::I2sDac& GetI2sDac();
    
    M40::I2s::I2sMicrophone& GetI2sMicrophone();

    M40::I2s::I2sMixer& GetI2sMixer();

    M40::PassiveBuzzer::PassiveBuzzer& GetPassiveBuzzer();

private:
    std::unique_ptr<M40::I2c::Lcd2004> _lcd2004 = nullptr;
    
    std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637> _tm1637CentralPanel = nullptr;
    
    std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637> _tm1637Player1 = nullptr;
    
    std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637> _tm1637Player2 = nullptr;
    
    std::array<
        std::unique_ptr<M40::I2c::Joystick>, 
        DeviceSettings::MCP23017_NUMBER_OF_JOYSTICKS> _joysticks;

    std::array<
        std::unique_ptr<M40::I2c::Led>,
        DeviceSettings::MCP23017_NUMBER_OF_LEDS> _leds;

    std::unique_ptr<M40::I2c::IoPins> _ioPins = nullptr;
    
    std::unique_ptr<M40::LedStrips::LedStrips> _ledStrips = nullptr;
    
    std::unique_ptr<M40::Spi::MicroSdCard> _microSdCard = nullptr;
    
    std::unique_ptr<M40::I2s::I2sDac> _i2sDac = nullptr;
    
    std::unique_ptr<M40::I2s::I2sMicrophone> _i2sMicrophone = nullptr;

    std::unique_ptr<M40::I2s::I2sMixer> _i2sMixer = nullptr;

    std::unique_ptr<M40::PassiveBuzzer::PassiveBuzzer> _passiveBuzzer = nullptr;
};
