#pragma once

#include <memory>

namespace M80
{
    namespace GpioService
    {
        class IGpioService;
    }

    namespace I2cService
    {
        class II2cService;
    }

    namespace Nvs
    {
        class INvs;
    }

    namespace Pwm
    {
        class IPwm;
    }

    namespace Spi
    {
        class ISpi;
    }

    namespace Random
    {
        class IRandom;
    }

    namespace Rmt
    {
        class IRmt;
    }

    namespace Uart
    {
        class IUart;
    }
}

namespace M81
{
    namespace Rtos
    {
        class IRtos;
    }

    namespace RtosQueue
    {
        class IRtosQueue;
    }
}

class ServicesContext
{
public:
    // Do not make = default.
    ServicesContext();
    
    ServicesContext(
        const ServicesContext&) = delete;

    ServicesContext& operator=(
        const ServicesContext&) = delete;

    ServicesContext(
        ServicesContext&&) = delete;

    ServicesContext& operator=(
        ServicesContext&&) = delete;
    
    // Do not make = default.
    ~ServicesContext();

    void SetRtos(
        std::unique_ptr<M81::Rtos::IRtos> rtos);

    void SetGpio(
        std::unique_ptr<M80::GpioService::IGpioService> gpioService);

    void SetI2c(
        std::unique_ptr<M80::I2cService::II2cService> i2cService);

    void SetSpi(
        std::unique_ptr<M80::Spi::ISpi> spi);

    void SetRmt(
        std::unique_ptr<M80::Rmt::IRmt> rmt);

    void SetRandom(
        std::unique_ptr<M80::Random::IRandom> random);

    void SetUart(
        std::unique_ptr<M80::Uart::IUart> uart);

    void SetNvs(
        std::unique_ptr<M80::Nvs::INvs> nvs);

    void SetPwm(
        std::unique_ptr<M80::Pwm::IPwm> pwm);

    M81::Rtos::IRtos& GetRtos();    

    M80::GpioService::IGpioService& GetGpio();    

    M80::I2cService::II2cService& GetI2c();  

    M80::Spi::ISpi& GetSpi();

    M80::Rmt::IRmt& GetRmt();

    M80::Random::IRandom& GetRandom();

    M80::Uart::IUart& GetUart();

    M80::Nvs::INvs& GetNvs();

    M80::Pwm::IPwm& GetPwm();

private:
    std::unique_ptr<M81::Rtos::IRtos> _rtos;

    std::unique_ptr<M80::GpioService::IGpioService> _gpioService;

    std::unique_ptr<M80::I2cService::II2cService> _i2cService;

    std::unique_ptr<M80::Spi::ISpi> _spi;

    std::unique_ptr<M80::Rmt::IRmt> _rmt;

    std::unique_ptr<M80::Random::IRandom> _random;

    std::unique_ptr<M80::Uart::IUart> _uart;

    std::unique_ptr<M80::Nvs::INvs> _nvs;

    std::unique_ptr<M80::Pwm::IPwm> _pwm;
};
