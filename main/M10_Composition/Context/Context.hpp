#pragma once

#include "UtilitiesContext.hpp"
#include "DomainModelsContext.hpp"
#include "DomainModelsQueueProcessorsContext.hpp"
#include "DeviceModelsContext.hpp"
#include "DeviceDriversContext.hpp"
#include "TaskDeviceDriversDelegatesContext.hpp"
#include "ServicesContext.hpp"
#include "TasksContext.hpp"
#include "QueuesContext.hpp"
#include "Applications/ApplicationsContext.hpp"
#include "Diagnostics/DiagnosticsContext.hpp"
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

    DomainModelsContext& GetDomainModels();

    DomainModelsQueueProcessorsContext& GetDomainModelsQueueProcessorsContext();

    DeviceModelsContext &GetDeviceModels();

    DeviceDriversContext& GetDeviceDrivers();
    
    TaskDeviceDriversDelegatesContext& GetTaskDeviceDriversDelegates();
        
    ServicesContext& GetServices();
    
    TasksContext& GetTasks();
    
    QueuesContext& GetQueues();

    ApplicationsContext& GetApplicationsContext();

    DiagnosticsContext& GetDiagnosticsContext();

    LedStripsContext& GetLedStripsContext();

    PassiveBuzzerContext& GetPassiveBuzzerContext();

    SevenSegmentsDisplaysContext& GetSevenSegmentsDisplaysContext();

    SpiContext& GetSpiContext();

private:
    UtilitiesContext _utilitiesContext;

    ServicesContext _servicesContext;

    DeviceModelsContext _deviceModelsContext;

    DomainModelsContext _domainModelsContext;

    DomainModelsQueueProcessorsContext _domainModelsQueueProcessorsContext;

    DeviceDriversContext _deviceDriversContext;

    TaskDeviceDriversDelegatesContext _taskDeviceDriversDelegatesContext;
    
    TasksContext _tasksContext;
    
    QueuesContext _queuesContext;

    ApplicationsContext _applicationsContext;

    DiagnosticsContext _diagnosticsContext;

    LedStripsContext _ledStripsContext;

    PassiveBuzzerContext _passiveBuzzerContext;

    SevenSegmentsDisplaysContext _sevenSegmentsDisplaysContext;

    SpiContext _spiContext;
};
