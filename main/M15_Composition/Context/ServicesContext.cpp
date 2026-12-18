#include "../../M80_Services/Gpio/IGpioService.hpp"
#include "../../M80_Services/SpiService/SpiService.hpp"
#include "../../M80_Services/RmtService/RmtService.hpp"
#include "../../M81_RtosServices/RtosService/RtosService.hpp"
#include "../../M80_Services/RandomService/IRandomService.hpp"
#include "../../M80_Services/UartService/UartService.hpp"
#include "../../M80_Services/NvsService/NvsService.hpp"
#include "../../M80_Services/PwmService/PwmService.hpp"
#include "../../M80_Services/I2sService/I2sService.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "ServicesContext.hpp"

ServicesContext::ServicesContext()
:
    _rtosService(nullptr),
    _gpioService(nullptr),
    _spiService(nullptr),
    _rmtService(nullptr),
    _randomService(nullptr),
    _uartService(nullptr),
    _nvsService(nullptr),
    _pwmService(nullptr),
    _i2sService(nullptr)
{
    // No functionality required.
}

ServicesContext::~ServicesContext() // NOSONAR S3490: no isdefault 
{
    // No actions needed. Do not make = default.
}

void ServicesContext::SetRtos(
    std::unique_ptr<M81::RtosService::IRtosService> rtosService)
{
    _rtosService = std::move(rtosService);
}

void ServicesContext::SetGpio(
    std::unique_ptr<M80::Gpio::IGpioService> gpioService)
{
    _gpioService = std::move(gpioService);
}

void ServicesContext::SetSpi(
    std::unique_ptr<M80::SpiService::ISpiService> spiService)
{
    _spiService = std::move(spiService);
}

void ServicesContext::SetRmt(
    std::unique_ptr<M80::RmtService::IRmtService> rmtService)
{
    _rmtService = std::move(rmtService);
}

void ServicesContext::SetRandom(
    std::unique_ptr<M80::RandomService::IRandomService> randomService)
{
    _randomService = std::move(randomService);
}

void ServicesContext::SetUart(
    std::unique_ptr<M80::UartService::IUartService> uartService)
{
    _uartService = std::move(uartService);
}

void ServicesContext::SetNvs(
    std::unique_ptr<M80::NvsService::INvsService> nvsService)
{
    _nvsService = std::move(nvsService);
}

void ServicesContext::SetPwm(
    std::unique_ptr<M80::PwmService::IPwmService> pwmService)
{
    _pwmService = std::move(pwmService);
}

void ServicesContext::SetI2sService(
    std::unique_ptr<M80::I2sService::II2sService> i2sService)
{
    _i2sService = std::move(i2sService);
}

M81::RtosService::IRtosService& ServicesContext::GetRtos()
{
    return *_rtosService;
}

M80::Gpio::IGpioService& ServicesContext::GetGpio()
{
    return *_gpioService;
}

M80::SpiService::ISpiService& ServicesContext::GetSpi()
{
    return *_spiService;
}

M80::RmtService::IRmtService& ServicesContext::GetRmt()
{
    return *_rmtService;
}

M80::RandomService::IRandomService& ServicesContext::GetRandom()
{
    return *_randomService;
}

M80::UartService::IUartService& ServicesContext::GetUart()
{
    return *_uartService;
}

M80::NvsService::INvsService& ServicesContext::GetNvs()
{
    return *_nvsService;
}

M80::PwmService::IPwmService& ServicesContext::GetPwm()
{
    return *_pwmService;
}

M80::I2sService::II2sService& ServicesContext::GetI2s()
{
    return *_i2sService;
}
