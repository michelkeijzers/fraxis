// @file Orchestrator.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Orchestrator.hpp"
#include "DeviceSettings.hpp"
#include "DeviceSettingsValidator.hpp"
#include "Tasks/DiagnosticsTask.hpp"
#include "Tasks/I2sTask.hpp"
#include "Tasks/LedStripsTask.hpp"
#include "Tasks/SpiTask.hpp"
#include "../M10_Composition/Builder.hpp"
#include "../M15_Composition/Context/DeviceModelsContext.hpp"
#include "../M15_Composition/Context/DeviceDriversContext.hpp"
#include "../M10_Composition/Context.hpp"
#include "../M20_Applications/ApplicationsTask.hpp"
#include "../M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../M40_DomainModels/I2s/I2sMicrophone/I2sMicrophone.hpp"
#include "../M40_DomainModels/I2s/I2sDac/I2sDac.hpp"
#include "../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../M50_DeviceModels/I2s/I2sDeviceModel.hpp"
#include "../M50_DeviceModels/I2s/Inmp1441/IInmp1441DeviceModel.hpp"
#include "../M50_DeviceModels/I2s/Max53987a/IMax53987aDeviceModel.hpp"
#include "../M60_DeviceDrivers/DeviceDriver.hpp"
#include "../M60_DeviceDrivers/Spi/MicroSdCard/MicroSdCardDeviceDriver.hpp"
#include "../M60_DeviceDrivers/I2s/I2sDeviceDriver.hpp"
#include "../M60_DeviceDrivers/I2s/Inmp1441/Inmp1441DeviceDriver.hpp"
#include "../M60_DeviceDrivers/I2s/Max53987a/Max53987aDeviceDriver.hpp"
#include "../M80_Services/NvsService/INvsService.hpp"
#include "../M80_Services/PwmService/IPwmService.hpp"
#include "../M80_Services/Gpio/GpioService.hpp"
#include "../M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "../M90_Utilities/Log/Log.hpp"
#include <list>
#include <cstdint>

namespace M80
{
    namespace I2s
    {
        class II2sService;
    }
        
    namespace Nvs
    {
        class INvsService;
    }
    
    namespace Pwm
    {
        class IPwmService;
    }

    namespace Spi
    {
        class ISpiService;
    }

    namespace Uart
    {
        class IUartService;
    }
}

using M10::Context;

Orchestrator::Orchestrator(
    M10::Builder& builder)
:   
    _builder(builder)
{
}

void Orchestrator::Initialize()
{
    _builder.Build();
    _context = &_builder.GetContext();

#ifdef ASSERTS_ENABLED
    ValidateDeviceSettings(_context->GetUtilities().GetAssert());
#endif

    InitializeServices();

    CreateLinks();

    InitializeDeviceModels();

    InitializeDevicesDrivers();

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

void Orchestrator::CreateLinks()
{
    // TODO: All following methods should be removed (top to bottom).
    LinkDeviceDriversToServices();
    LinkDeviceDriversToI2sTask();

    // Link all instances from bottom to top. 
    // All other instances have been coupled in the constructors in the build phase.
    LinkServicesToQueues();
}

void Orchestrator::LinkDeviceDriversToServices()
{
    Context& contextRef = *_context;
    DeviceDriversContext& deviceDriversContext = contextRef.GetDeviceDrivers();

    M80::I2sService::II2sService& i2sService = contextRef.GetServices().GetI2s();
    deviceDriversContext.GetSpecificTypedI2sDeviceDriver().SetI2s(i2sService);
    deviceDriversContext.GetI2sTypedInmp1441DeviceDriver().SetI2s(i2sService);
    deviceDriversContext.GetI2sTypedMax53987aDeviceDriver().SetI2s(i2sService);
}

void Orchestrator::LinkDeviceDriversToI2cTask()
{
    Context& contextRef = *_context;
    DeviceDriversContext& deviceDriversContext = contextRef.GetDeviceDrivers();

    deviceDriversContext.GetSpecificTypedLcd2004DeviceDriver().SetRtosTask(
        contextRef.GetTasks().GetI2cTask().GetRtosTask());
}

void Orchestrator::LinkDeviceDriversToI2sTask()
{
    Context& contextRef = *_context;
    DeviceDriversContext& deviceDriversContext = contextRef.GetDeviceDrivers();

    deviceDriversContext.GetSpecificTypedI2sDeviceDriver().SetRtosTask(
        contextRef.GetTasks().GetI2sTask().GetRtosTask());
    deviceDriversContext.GetI2sTypedInmp1441DeviceDriver().SetRtosTask(
        contextRef.GetTasks().GetI2sTask().GetRtosTask());
    deviceDriversContext.GetI2sTypedMax53987aDeviceDriver().SetRtosTask(
        contextRef.GetTasks().GetI2sTask().GetRtosTask());
}

void Orchestrator::LinkServicesToQueues()
{
    Context& contextRef = *_context;

    contextRef.GetUtilities().GetLog().SetDiagnostics(
        contextRef.GetQueues().GetDiagnosticsQueue(),
        contextRef.GetQueues().GetDiagnosticsQueueWriter());
}

void Orchestrator::InitializeServices()
{
    Context& contextRef = *_context;

    auto& nvs = contextRef.GetServices().GetNvs();
    nvs.Initialize();
}

void Orchestrator::InitializeDeviceModels()
{
    Context& contextRef = *_context;
    auto& deviceModels = contextRef.GetDeviceModels();

    // TODO SD Init
    deviceModels.GetMicroSdCardDeviceModel().Initialize();

    auto& i2sDeviceModel = deviceModels.GetSpecificTypedI2sDeviceModel();
    i2sDeviceModel.SetPort(DeviceSettings::I2S_PORT);
    i2sDeviceModel.SetBclkPin(DeviceSettings::PIN_I2S_BCLK);
    i2sDeviceModel.SetWsPin(DeviceSettings::PIN_I2S_WS);
    i2sDeviceModel.SetDinPin(DeviceSettings::PIN_I2S_DIN);
    i2sDeviceModel.SetDoutPin(DeviceSettings::PIN_I2S_DOUT);
    i2sDeviceModel.SetSampleRate(DeviceSettings::I2S_SAMPLE_RATE);
    i2sDeviceModel.SetBitsPerSample(DeviceSettings::I2S_BITS_PER_SAMPLE);
    i2sDeviceModel.SetChannels(DeviceSettings::I2S_CHANNELS);
    deviceModels.GetI2sDeviceModel().Initialize();

    deviceModels.GetSpecificTypedInmp1441DeviceModel().SetI2sPort(DeviceSettings::I2S_PORT);
    deviceModels.GetInmp1441DeviceModel().Initialize();

    deviceModels.GetSpecificTypedMax53987aDeviceModel().SetI2sPort(DeviceSettings::I2S_PORT);
    deviceModels.GetMax53987aDeviceModel().Initialize();
}

void Orchestrator::InitializeDevicesDrivers()
{
    Context& contextRef = *_context;
    DeviceDriversContext& deviceDriversContext = contextRef.GetDeviceDrivers();

    deviceDriversContext.GetSpiTypedSpiDeviceDriver().Initialize();

    deviceDriversContext.GetI2sTypedI2sDeviceDriver().SetConfiguration(
        DeviceSettings::I2S_PORT, 
        DeviceSettings::PIN_I2S_BCLK, 
        DeviceSettings::PIN_I2S_WS, 
        DeviceSettings::PIN_I2S_DIN, 
        DeviceSettings::PIN_I2S_DOUT, 
        DeviceSettings::I2S_SAMPLE_RATE, 
        DeviceSettings::I2S_BITS_PER_SAMPLE, 
        DeviceSettings::I2S_CHANNELS);
    deviceDriversContext.GetI2sTypedI2sDeviceDriver().Initialize();

    deviceDriversContext.GetI2sTypedInmp1441DeviceDriver().SetConfiguration(
        DeviceSettings::I2S_PORT, 
        DeviceSettings::PIN_I2S_BCLK, 
        DeviceSettings::PIN_I2S_WS,
        DeviceSettings::PIN_I2S_DIN, 
        DeviceSettings::PIN_I2S_DOUT, 
        DeviceSettings::I2S_SAMPLE_RATE, 
        DeviceSettings::I2S_BITS_PER_SAMPLE, 
        DeviceSettings::I2S_CHANNELS);
    deviceDriversContext.GetI2sTypedInmp1441DeviceDriver().Initialize();

    deviceDriversContext.GetI2sTypedMax53987aDeviceDriver().SetConfiguration(
        DeviceSettings::I2S_PORT, 
        DeviceSettings::PIN_I2S_BCLK, 
        DeviceSettings::PIN_I2S_WS, 
        DeviceSettings::PIN_I2S_DIN, 
        DeviceSettings::PIN_I2S_DOUT, 
        DeviceSettings::I2S_SAMPLE_RATE, 
        DeviceSettings::I2S_BITS_PER_SAMPLE, 
        DeviceSettings::I2S_CHANNELS);
    deviceDriversContext.GetI2sTypedMax53987aDeviceDriver().Initialize();
}

void Orchestrator::InitializeTasks()
{
    Context& contextRef = *_context;

    auto& applicationsTask = contextRef.GetTasks().GetApplicationsTask();

    auto& spiTask = contextRef.GetTasks().GetSpiTask();
    spiTask.Initialize();

    auto& diagnosticsTask = contextRef.GetTasks().GetDiagnosticsTask();
    diagnosticsTask.Initialize();

    auto& i2sTask = contextRef.GetTasks().GetI2sTask();
    i2sTask.Initialize();

    applicationsTask.Initialize();

    contextRef.GetPassiveBuzzerContext().Initialize();

    contextRef.GetLedStripsContext().Initialize();
}

void Orchestrator::StartTasks()
{
    _context->GetUtilities().GetLog().Entry(M30::Types::ETaskId::System, "Orchestrator::StartTasks()");

    Context& contextRef = *_context;

    auto& applicationsTask = contextRef.GetTasks().GetApplicationsTask();
    applicationsTask.GetRtosTask().Start();

    auto& spiTask = contextRef.GetTasks().GetSpiTask();
    spiTask.GetRtosTask().Start();
        
    auto& diagnosticsTask = contextRef.GetTasks().GetDiagnosticsTask();
    diagnosticsTask.GetRtosTask().Start();

    auto& i2sTask = contextRef.GetTasks().GetI2sTask();
    i2sTask.GetRtosTask().Start();

    contextRef.GetLedStripsContext().GetTask().GetRtosTask().Start();

    _context->GetUtilities().GetLog().Exit(M30::Types::ETaskId::System, "Orchestrator::StartTasks()");
}
