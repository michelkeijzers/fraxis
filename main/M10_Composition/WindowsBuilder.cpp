// @file WindowsBuilder.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "WindowsBuilder.hpp"

#include "../M80_Services/GpioService/HostGpioService.hpp"
#include "../M80_Services/I2cService/HostI2cService.hpp"
#include "../M80_Services/NvsService/HostNvsService.hpp"
#include "../M80_Services/PwmService/HostPwmService.hpp"
#include "../M80_Services/RandomService/HostRandomService.hpp"
#include "../M80_Services/RmtService/HostRmtService.hpp"
#include "../M80_Services/SpiService/HostSpiService.hpp"
#include "../M80_Services/UartService/HostUartService.hpp"
#include "../M81_RtosServices/RtosQueue/HostRtosQueue.hpp"
#include "../M81_RtosServices/RtosService/HostRtosService.hpp"

namespace M10
{
    void WindowsBuilder::BuildServicesContext()
    {
        M90::Assert::IAssert& assert = GetContext().GetUtilities().GetAssert();

        ServicesContext& servicesContext = GetContext().GetServices();
        servicesContext.SetRtos(
            std::make_unique<M81::RtosService::HostRtosService>(assert));
        servicesContext.SetGpio(
            std::make_unique<M80::GpioService::HostGpioService>(assert));
        servicesContext.SetI2c(
            std::make_unique<M80::I2cService::HostI2cService>(assert));
        servicesContext.SetSpi(
            std::make_unique<M80::SpiService::HostSpiService>(assert));
        servicesContext.SetRmt(
            std::make_unique<M80::RmtService::HostRmtService>(assert));
        servicesContext.SetRandom(
            std::make_unique<M80::RandomService::HostRandomService>(assert));
        servicesContext.SetUart(
            std::make_unique<M80::UartService::HostUartService>(assert));
        servicesContext.SetNvs(
            std::make_unique<M80::NvsService::HostNvsService>(assert));
        servicesContext.SetPwm(
            std::make_unique<M80::PwmService::HostPwmService>(assert));
    }
} // namespace M10
