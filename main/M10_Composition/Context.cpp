// @file Context.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Context.hpp"

namespace M10
{
    Context::Context() : _utilitiesContext()
    {
        // No actions required
    }

    ServicesContext& Context::GetServices() 
    {
        return _servicesContext; 
    }

    UtilitiesContext& Context::GetUtilities()
    {
        return _utilitiesContext; 
    }

    Applications::ApplicationsContext& Context::GetApplicationsContext()
    {
        return _applicationsContext;
    }

    Diagnostics::DiagnosticsContext& Context::GetDiagnosticsContext()
    {
        return _diagnosticsContext;
    }

    PassiveBuzzer::PassiveBuzzerContext& Context::GetPassiveBuzzerContext()
    {
        return _passiveBuzzerContext;
    }

    I2c::I2cContext& Context::GetI2cContext() 
    {
        return _i2cContext; 
    }

    LedStrips::LedStripsContext& Context::GetLedStripsContext()
    {
        return _ledStripsContext;
    }

    SevenSegmentsDisplays::SevenSegmentsDisplaysContext&
    Context::GetSevenSegmentsDisplaysContext()
    {
        return _sevenSegmentsDisplaysContext;
    }

    Spi::SpiContext& Context::GetSpiContext() 
    {
        return _spiContext; 
    }
} // namespace M10