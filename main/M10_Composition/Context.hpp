#pragma once

#include "UtilitiesContext.hpp"
#include "ServicesContext.hpp"
#include "Applications/ApplicationsContext.hpp"
#include "Diagnostics/DiagnosticsContext.hpp"
#include "I2c/I2cContext.hpp"
#include "LedStrips/LedStripsContext.hpp"
#include "PassiveBuzzer/PassiveBuzzerContext.hpp"
#include "SevenSegmentsDisplays/SevenSegmentsDisplaysContext.hpp"
#include "Spi/SpiContext.hpp"
#include <memory>


class Context
{
public:
    Context();

    Context(
        const Context&) = default;

    Context& operator=(
        const Context&) = default;

    Context(
        Context&&) = default;

    Context& operator=(
        Context&&) = default;

    ~Context() = default;

    UtilitiesContext &GetUtilities();

    ServicesContext& GetServices();
    
    ApplicationsContext& GetApplicationsContext();

    DiagnosticsContext& GetDiagnosticsContext();

    I2cContext& GetI2cContext();

    LedStripsContext& GetLedStripsContext();

    PassiveBuzzerContext& GetPassiveBuzzerContext();

    SevenSegmentsDisplaysContext& GetSevenSegmentsDisplaysContext();

    SpiContext& GetSpiContext();

private:
    UtilitiesContext _utilitiesContext;

    ServicesContext _servicesContext;

    ApplicationsContext _applicationsContext;

    DiagnosticsContext _diagnosticsContext;

    I2cContext _i2cContext;

    LedStripsContext _ledStripsContext;

    PassiveBuzzerContext _passiveBuzzerContext;

    SevenSegmentsDisplaysContext _sevenSegmentsDisplaysContext;

    SpiContext _spiContext;
};
