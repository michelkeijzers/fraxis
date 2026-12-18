#include "WindowsBuilder.hpp"

#include "../../M80_Services/Gpio/WindowsGpio.hpp"
#include "../../M80_Services/SpiService/WindowsSpiService.hpp"
#include "../../M80_Services/RmtService/WindowsRmtService.hpp"
#include "../../M80_Services/RandomService/WindowsRandomService.hpp"
#include "../../M80_Services/UartService/WindowsUartService.hpp"
#include "../../M80_Services/NvsService/WindowsNvsService.hpp"
#include "../../M80_Services/PwmService/WindowsPwmService.hpp"
#include "../../M80_Services/I2sService/WindowsI2sService.hpp"
#include "../../M81_RtosServices/RtosService/WindowsRtosService.hpp"
#include "../../M81_RtosServices/RtosQueue/WindowsRtosQueue.hpp"


void WindowsBuilder::BuildServicesContext()
{
    M90::Assert::IAssert& assert = GetContext().GetUtilities().GetAssert();

    ServicesContext& servicesContext = GetContext().GetServices();
    servicesContext.SetRtos(std::make_unique<M81::RtosService::WindowsRtosService>(assert));
    servicesContext.SetGpio(std::make_unique<M80::Gpio::WindowsGpio>(assert));
    servicesContext.SetSpi(std::make_unique<M80::SpiService::WindowsSpiService>(assert));
    servicesContext.SetRmt(std::make_unique<M80::RmtService::WindowsRmtService>(assert));
    servicesContext.SetRandom(std::make_unique<M80::RandomService::WindowsRandomService>(assert));
    servicesContext.SetUart(std::make_unique<M80::UartService::WindowsUartService>(assert));
    servicesContext.SetNvs(std::make_unique<M80::NvsService::WindowsNvsService>(assert));
    servicesContext.SetPwm(std::make_unique<M80::PwmService::WindowsPwmService>(assert));
    servicesContext.SetI2sService(std::make_unique<M80::I2sService::WindowsI2sService>(assert));
}
