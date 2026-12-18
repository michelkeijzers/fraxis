// @file ServicesContext.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ServicesContext.hpp"
#include "../M80_Services/GpioService/IGpioService.hpp"
#include "../M80_Services/I2cService/I2cService.hpp"
#include "../M80_Services/NvsService/NvsService.hpp"
#include "../M80_Services/PwmService/PwmService.hpp"
#include "../M80_Services/RandomService/IRandomService.hpp"
#include "../M80_Services/RmtService/RmtService.hpp"
#include "../M80_Services/SpiService/SpiService.hpp"
#include "../M80_Services/UartService/UartService.hpp"
#include "../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../M81_RtosServices/RtosService/RtosService.hpp"

namespace M10
{
    ServicesContext::ServicesContext()
    :
        _rtosService(nullptr),
        _gpioService(nullptr), 
        _i2cService(nullptr),
        _spiService(nullptr),
        _rmtService(nullptr),
        _randomService(nullptr),
        _uartService(nullptr), 
        _nvsService(nullptr), 
        _pwmService(nullptr)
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

    M81::RtosService::IRtosService& ServicesContext::GetRtos()
    {
        return *_rtosService;
    }

    M80::GpioService::IGpioService& ServicesContext::GetGpio()
    {
        return *_gpioService;
    }

    M80::I2cService::II2cService& ServicesContext::GetI2c()
    {
        return *_i2cService;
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
} // namespace M10
