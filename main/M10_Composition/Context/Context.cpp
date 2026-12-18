#include "Context.hpp"

Context::Context()
:
    _utilitiesContext()
{
    // No actions required
}

ServicesContext& Context::GetServices() 
{ 
    return _servicesContext; 
}

UtilitiesContext &Context::GetUtilities() 
{
    return _utilitiesContext;
}

ApplicationsContext& Context::GetApplicationsContext()
{
    return _applicationsContext;
}

DiagnosticsContext& Context::GetDiagnosticsContext()
{
    return _diagnosticsContext;
}

PassiveBuzzerContext& Context::GetPassiveBuzzerContext()
{
    return _passiveBuzzerContext;
}

I2cContext& Context::GetI2cContext()
{
    return _i2cContext;
}

LedStripsContext& Context::GetLedStripsContext()
{
    return _ledStripsContext;
}

SevenSegmentsDisplaysContext& Context::GetSevenSegmentsDisplaysContext()
{
    return _sevenSegmentsDisplaysContext;
}

SpiContext& Context::GetSpiContext()
{
    return _spiContext;
}