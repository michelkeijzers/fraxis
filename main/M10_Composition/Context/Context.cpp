#include "Context.hpp"

Context::Context()
:
    _utilitiesContext(),
    _deviceDriversContext(_utilitiesContext.GetAssert())
{
    // No actions required
}

DomainModelsContext& Context::GetDomainModels() 
{
    return _domainModelsContext; 
}

DomainModelsQueueProcessorsContext& Context::GetDomainModelsQueueProcessorsContext()
{
    return _domainModelsQueueProcessorsContext;
}

DeviceDriversContext& Context::GetDeviceDrivers()
{
    return _deviceDriversContext;
}

TaskDeviceDriversDelegatesContext& Context::GetTaskDeviceDriversDelegates()
{
    return _taskDeviceDriversDelegatesContext;
}

DeviceModelsContext& Context::GetDeviceModels() 
{ 
    return _deviceModelsContext;
}

ServicesContext& Context::GetServices() 
{ 
    return _servicesContext; 
}

UtilitiesContext &Context::GetUtilities() 
{
    return _utilitiesContext;
}

TasksContext &Context::GetTasks() {
    return _tasksContext; 
}

QueuesContext& Context::GetQueues() 
{ 
    return _queuesContext;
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