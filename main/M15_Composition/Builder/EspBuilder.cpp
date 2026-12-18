#ifdef ESP_PLATFORM

#include "EspBuilder.hpp"

#include "../../M80_Services/Gpio/EspGpioService.hpp"
#include "../../M80_Services/I2cService/EspI2cService.hpp"
#include "../../M80_Services/SpiService/EspSpiService.hpp"
#include "../../M80_Services/RmtService/EspRmtService.hpp"
#include "../../M81_RtosServices/RtosService/EspRtosService.hpp"
#include "../../M81_RtosServices/RtosQueue/EspRtosQueue.hpp"
#include "../../M80_Services/RandomService/EspRandomService.hpp"
#include "../../M80_Services/UartService/EspUartService.hpp"
#include "../../M80_Services/NvsService/EspNvsService.hpp"
#include "../../M80_Services/PwmService/EspPwmService.hpp"
#include "../../M80_Services/I2sService/EspI2sService.hpp"
#include "../../M81_RtosServices/RtosService/EspRtosService.hpp"

void EspBuilder::BuildServicesContext()
{
    M90::Assert::IAssert& assert = GetContext().GetUtilities().GetAssert();
    
    auto& services = GetContext().GetServices();
    services.SetRtos(std::make_unique<M81::RtosService::EspRtosService>(assert));
    services.SetGpio(std::make_unique<M80::Gpio::EspGpioService>(assert));
    services.SetI2c(std::make_unique<M80::I2cService::EspI2cService>(assert));
    services.SetSpi(std::make_unique<M80::SpiService::EspSpiService>(assert));
    services.SetRmt(std::make_unique<M80::RmtService::EspRmtService>(assert));
    services.SetRandom(std::make_unique<M80::RandomService::EspRandomService>(assert));
    services.SetUart(std::make_unique<M80::UartService::EspUartService>(assert));
    services.SetNvs(std::make_unique<M80::NvsService::EspNvsService>(assert));
    services.SetPwm(std::make_unique<M80::PwmService::EspPwmService>(assert));
    services.SetI2sService(std::make_unique<M80::I2sService::EspI2sService>(assert));
}

#endif // ESP_PLATFORM
