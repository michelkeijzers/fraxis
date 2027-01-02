// @file Orchestrator.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Orchestrator.hpp"
#include "DeviceSettings.hpp"
#include "DeviceSettingsValidator.hpp"
#include "Tasks/DiagnosticsTask.hpp"
#include "Tasks/I2cTask.hpp"
#include "Tasks/LedStripsTask.hpp"
#include "Tasks/SevenSegmentsDisplaysTask.hpp"
#include "Tasks/SpiTask.hpp"
#include "../M10_Composition/Builder.hpp"
#include "../M10_Composition/Context.hpp"
#include "../M20_Applications/ApplicationsTask.hpp"
#include "../M40_DomainModels/I2c/IoPins/IoPinsDomainModel.hpp"
#include "../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../M50_DeviceModels/I2c/Ds3231/IDs3231DeviceModel.hpp"
#include "../M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.hpp"
#include "../M60_DeviceDrivers/DeviceDriver.hpp"
#include "../M60_DeviceDrivers/I2c/I2cDeviceDriver.hpp"
#include "../M60_DeviceDrivers/I2c/Lcd2004/ILcd2004DeviceDriver.hpp"
#include "../M60_DeviceDrivers/I2c/Mcp23017/IMcp23017DeviceDriver.hpp"
#include "../M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"
#include "../M80_Services/NvsService/INvsService.hpp"
#include "../M80_Services/PwmService/IPwmService.hpp"
#include "../M80_Services/GpioService/GpioService.hpp"
#include "../M80_Services/I2cService/I2cService.hpp"
#include "../M80_Services/SpiService/SpiService.hpp"
#include "../M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include "../M90_Utilities/Log/Log.hpp"
#include <list>
#include <cstdint>

namespace M80
{
    namespace I2c
    {
        class II2cService;
    }

    namespace Nvs
    {
        class INvsService;
    }
    
    namespace Pwm
    {
       class IPwmService;
    }
        
    namespace Uart
    {
        class IUartService;
    }
}

namespace M00
{
    Orchestrator::Orchestrator(
        M10::Builder& builder)
    :   
        _builder(builder)
    {
        // No functionality required.
    }

    void Orchestrator::Initialize()
    {
        _builder.Build();
        _context = &_builder.GetContext();

    #ifdef ASSERTS_ENABLED
        ValidateDeviceSettings(_context->GetUtilities().GetAssert());
    #endif

        InitializeServices();

        InitializeTasks();
    }

    #ifdef ASSERTS_ENABLED
    void Orchestrator::ValidateDeviceSettings(
        M90::Assert::IAssert& assert) const
    {
        DeviceSettingsValidator validator(assert);
        validator.Validate();
    }
    #endif // TRACE_ENABLED

    bool Orchestrator::InitializeServices()
    {
        M10::Context& contextRef = *_context;

        auto& nvs = contextRef.GetServices().GetNvs();
        const esp_err_t result = nvs.Initialize();
        if (result != ESP_OK)
        {
            contextRef.GetUtilities().GetLog().Text(
                M30::Types::ETaskId::System,
                "NVS initialization failed",
                M30::Types::ELogLevel::Error);
            return false;
        }
        return true;
    }

    void Orchestrator::InitializeTasks()
    {
        M10::Context& contextRef = *_context;

        contextRef.GetApplicationsContext().Initialize();
        contextRef.GetI2cContext().Initialize();
        contextRef.GetDiagnosticsContext().Initialize();
        contextRef.GetLedStripsContext().Initialize();
        contextRef.GetPassiveBuzzerContext().Initialize();
        contextRef.GetSevenSegmentsDisplaysContext().Initialize();
        contextRef.GetSpiContext().Initialize();
    }

    void Orchestrator::StartTasks()
    {
        _context->GetUtilities().GetLog().Entry(
            M30::Types::ETaskId::System, "Orchestrator::StartTasks()");

        M10::Context& contextRef = *_context;

        // Reset the watchdog after initialization, just before tasks start.
        // Initialization can take longer than a task heartbeat timeout.
        contextRef.GetDiagnosticsContext().GetWatchDog().Reset();

        contextRef.GetApplicationsContext().GetTask().GetRtosTask().Start();
        contextRef.GetDiagnosticsContext().GetTask().GetRtosTask().Start();
        contextRef.GetI2cContext().GetTask().GetRtosTask().Start();
        contextRef.GetLedStripsContext().GetTask().GetRtosTask().Start();
        contextRef.GetPassiveBuzzerContext().GetTask().GetRtosTask().Start();
        contextRef.GetSevenSegmentsDisplaysContext().GetTask().GetRtosTask().Start();
        contextRef.GetSpiContext().GetTask().GetRtosTask().Start();

        _context->GetUtilities().GetLog().Exit(
            M30::Types::ETaskId::System, "Orchestrator::StartTasks()");
    }
}
