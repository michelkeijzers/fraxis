#include "../M80_Services/GpioService/IGpioService.hpp"
#include "../M80_Services/I2cService/I2cService.hpp"
#include "../M80_Services/Spi/Spi.hpp"
#include "../M80_Services/Rmt/Rmt.hpp"
#include "../M81_RtosServices/Rtos/Rtos.hpp"
#include "../M80_Services/Random/IRandom.hpp"
#include "../M80_Services/Uart/Uart.hpp"
#include "../M80_Services/Nvs/Nvs.hpp"
#include "../M80_Services/Pwm/Pwm.hpp"
#include "../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "ServicesContext.hpp"

ServicesContext::ServicesContext()
:
    _rtos(nullptr),
    _gpioService(nullptr),
    _i2cService(nullptr),
    _spi(nullptr),
    _rmt(nullptr),
    _random(nullptr),
    _uart(nullptr),
    _nvs(nullptr),
    _pwm(nullptr)
{
    // No functionality required.
}

ServicesContext::~ServicesContext() // NOSONAR S3490: no isdefault 
{
    // No actions needed. Do not make = default.
}

void ServicesContext::SetRtos(
    std::unique_ptr<M81::Rtos::IRtos> rtos)
{
    _rtos = std::move(rtos);
}

void ServicesContext::SetGpio(
    std::unique_ptr<M80::GpioService::IGpioService> gpioService)
{
    _gpioService = std::move(gpioService);
}

void ServicesContext::SetI2c(
    std::unique_ptr<M80::I2cService::II2cService> i2cService)
{
    _i2cService = std::move(i2cService);
}

void ServicesContext::SetSpi(
    std::unique_ptr<M80::Spi::ISpi> spi)
{
    _spi = std::move(spi);
}

void ServicesContext::SetRmt(
    std::unique_ptr<M80::Rmt::IRmt> rmt)
{
    _rmt = std::move(rmt);
}

void ServicesContext::SetRandom(
    std::unique_ptr<M80::Random::IRandom> random)
{
    _random = std::move(random);
}

void ServicesContext::SetUart(
    std::unique_ptr<M80::Uart::IUart> uart)
{
    _uart = std::move(uart);
}

void ServicesContext::SetNvs(
    std::unique_ptr<M80::Nvs::INvs> nvs)
{
    _nvs = std::move(nvs);
}

void ServicesContext::SetPwm(
    std::unique_ptr<M80::Pwm::IPwm> pwm)
{
    _pwm = std::move(pwm);
}

M81::Rtos::IRtos& ServicesContext::GetRtos()
{
    return *_rtos;
}

M80::GpioService::IGpioService& ServicesContext::GetGpio()
{
    return *_gpioService;
}

M80::I2cService::II2cService& ServicesContext::GetI2c()
{
    return *_i2cService;
}

M80::Spi::ISpi& ServicesContext::GetSpi()
{
    return *_spi;
}

M80::Rmt::IRmt& ServicesContext::GetRmt()
{
    return *_rmt;
}

M80::Random::IRandom& ServicesContext::GetRandom()
{
    return *_random;
}

M80::Uart::IUart& ServicesContext::GetUart()
{
    return *_uart;
}

M80::Nvs::INvs& ServicesContext::GetNvs()
{
    return *_nvs;
}

M80::Pwm::IPwm& ServicesContext::GetPwm()
{
    return *_pwm;
}
