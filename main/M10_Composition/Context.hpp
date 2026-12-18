// @file Context.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Applications/ApplicationsContext.hpp"
#include "Diagnostics/DiagnosticsContext.hpp"
#include "I2c/I2cContext.hpp"
#include "LedStrips/LedStripsContext.hpp"
#include "PassiveBuzzer/PassiveBuzzerContext.hpp"
#include "ServicesContext.hpp"
#include "SevenSegmentsDisplays/SevenSegmentsDisplaysContext.hpp"
#include "Spi/SpiContext.hpp"
#include "UtilitiesContext.hpp"
#include <memory>

namespace M10
{
    class Context
    {
    public:
        Context();

        Context(const Context& ) = default;

        Context& operator=(const Context& ) = default;

        Context(Context &&) = default;

        Context& operator=(Context &&) = default;

        ~Context() = default;

        UtilitiesContext& GetUtilities();

        ServicesContext& GetServices();

        Applications::ApplicationsContext& GetApplicationsContext();

        Diagnostics::DiagnosticsContext& GetDiagnosticsContext();

        I2c::I2cContext& GetI2cContext();

        LedStrips::LedStripsContext& GetLedStripsContext();

        PassiveBuzzer::PassiveBuzzerContext& GetPassiveBuzzerContext();

        SevenSegmentsDisplays::SevenSegmentsDisplaysContext& 
        GetSevenSegmentsDisplaysContext();

        Spi::SpiContext& GetSpiContext();

    private:
        UtilitiesContext _utilitiesContext;

        ServicesContext _servicesContext;

        Applications::ApplicationsContext _applicationsContext;

        Diagnostics::DiagnosticsContext _diagnosticsContext;

        I2c::I2cContext _i2cContext;

        LedStrips::LedStripsContext _ledStripsContext;

        PassiveBuzzer::PassiveBuzzerContext _passiveBuzzerContext;

        SevenSegmentsDisplays::SevenSegmentsDisplaysContext
            _sevenSegmentsDisplaysContext;

        Spi::SpiContext _spiContext;
    };
} // namespace M10
