// @file ServicesContext.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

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

    namespace NvsService
    {
        class INvsService;
    }

    namespace PwmService
    {
        class IPwmService;
    }

    namespace SpiService
    {
        class ISpiService;
    }

    namespace RandomService
    {
        class IRandomService;
    }

    namespace RmtService
    {
        class IRmtService;
    }

    namespace UartService
    {
        class IUartService;
    }
} // namespace M80

namespace M81
{
    namespace RtosService
    {
        class IRtosService;
    }

    namespace RtosQueue
    {
        class IRtosQueue;
    }
} // namespace M81

namespace M10
{
    class ServicesContext
    {
    public:
        // Do not make = default.
        ServicesContext();

        ServicesContext(const ServicesContext& ) = delete;

        ServicesContext& operator=(const ServicesContext& ) = delete;

        ServicesContext(ServicesContext &&) = delete;

        ServicesContext& operator=(ServicesContext &&) = delete;

        // Do not make = default.
        ~ServicesContext();

        void SetRtos(std::unique_ptr<M81::RtosService::IRtosService> rtosService);

        void SetGpio(std::unique_ptr<M80::GpioService::IGpioService> gpioService);

        void SetI2c(std::unique_ptr<M80::I2cService::II2cService> i2cService);

        void SetSpi(std::unique_ptr<M80::SpiService::ISpiService> spiService);

        void SetRmt(std::unique_ptr<M80::RmtService::IRmtService> rmtService);

        void SetRandom(
            std::unique_ptr<M80::RandomService::IRandomService> randomService);

        void
        SetUart(std::unique_ptr<M80::UartService::IUartService> uartService);

        void SetNvs(std::unique_ptr<M80::NvsService::INvsService> nvsService);

        void SetPwm(std::unique_ptr<M80::PwmService::IPwmService> pwmService);

        M81::RtosService::IRtosService& GetRtos();

        M80::GpioService::IGpioService& GetGpio();

        M80::I2cService::II2cService& GetI2c();

        M80::SpiService::ISpiService& GetSpi();

        M80::RmtService::IRmtService& GetRmt();

        M80::RandomService::IRandomService& GetRandom();

        M80::UartService::IUartService& GetUart();

        M80::NvsService::INvsService& GetNvs();

        M80::PwmService::IPwmService& GetPwm();

    private:
        std::unique_ptr<M81::RtosService::IRtosService> _rtosService;

        std::unique_ptr<M80::GpioService::IGpioService> _gpioService;

        std::unique_ptr<M80::I2cService::II2cService> _i2cService;

        std::unique_ptr<M80::SpiService::ISpiService> _spiService;

        std::unique_ptr<M80::RmtService::IRmtService> _rmtService;

        std::unique_ptr<M80::RandomService::IRandomService> _randomService;

        std::unique_ptr<M80::UartService::IUartService> _uartService;

        std::unique_ptr<M80::NvsService::INvsService> _nvsService;

        std::unique_ptr<M80::PwmService::IPwmService> _pwmService;
    };
} // namespace M10
