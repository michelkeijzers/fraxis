#include "Orchestrator.hpp"
#include "DeviceSettings.hpp"
#include "DeviceSettingsValidator.hpp"
#include "Tasks/DiagnosticsTask.hpp"
#include "Tasks/I2cTask.hpp"
#include "Tasks/LedStripsTask.hpp"
#include "Tasks/SevenSegmentsDisplaysTask.hpp"
#include "Tasks/SpiTask.hpp"
#include "../M10_Composition/Builder/Builder.hpp"
#include "../M10_Composition/Context/DeviceModelsContext.hpp"
#include "../M10_Composition/Context/DeviceDriversContext.hpp"
#include "../M10_Composition/Context/Context.hpp"
#include "../M20_Applications/ApplicationsTask.hpp"
#include "../M40_DomainModels/I2c/IoPins/IoPins.hpp"
#include "../M40_DomainModels/I2c/Lcd2004/Lcd2004.hpp"
#include "../M40_DomainModels/SevenSegmentsDisplays/Tm1637.hpp"
#include "../M40_DomainModels/Spi/MicroSdCard/MicroSdCard.hpp"
#include "../M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../M50_DeviceModels/I2c/Ds3231/IDs3231DeviceModel.hpp"
#include "../M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.hpp"
#include "../M60_DeviceDrivers/DeviceDriver.hpp"
#include "../M60_DeviceDrivers/I2c/I2cDeviceDriver.hpp"
#include "../M60_DeviceDrivers/I2c/Lcd2004/ILcd2004DeviceDriver.hpp"
#include "../M60_DeviceDrivers/I2c/Mcp23017/IMcp23017DeviceDriver.hpp"
#include "../M60_DeviceDrivers/SevenSegmentsDisplays/Tm1637DeviceDriver.hpp"
#include "../M60_DeviceDrivers/Spi/MicroSdCard/MicroSdCardDeviceDriver.hpp"
#include "../M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"
#include "../M80_Services/Nvs/INvs.hpp"
#include "../M80_Services/Pwm/IPwm.hpp"
#include "../M80_Services/Gpio/Gpio.hpp"
#include "../M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "../M90_Utilities/Log/Log.hpp"
#include <list>
#include <cstdint>

namespace M80
{
    namespace I2c
    {
        class II2c;
    }

    namespace Nvs
    {
        class INvs;
    }
    
    namespace Pwm
    {
       class IPwm;
    }

    namespace Spi
    {
        class ISpi;
    }

    namespace Uart
    {
        class IUart;
    }
}

Orchestrator::Orchestrator(
    Builder& builder)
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
    LinkDeviceDriversToI2cTask();

    // Link all instances from bottom to top. 
    // All other instances have been coupled in the constructors in the build phase.
    LinkServicesToQueues();
}

void Orchestrator::LinkDeviceDriversToI2cTask()
{
    Context& contextRef = *_context;
    DeviceDriversContext& deviceDriversContext = contextRef.GetDeviceDrivers();

    deviceDriversContext.GetSpecificTypedLcd2004DeviceDriver().SetRtosTask(
        contextRef.GetTasks().GetI2cTask().GetRtosTask());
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

    auto& lcd2004DeviceModel = deviceModels.GetSpecificTypedLcd2004DeviceModel();
    lcd2004DeviceModel.SetI2cAddress(DeviceSettings::I2C_ADDRESS_LCD2004);
    deviceModels.GetLcd2004DeviceModel().Initialize();
    std::list inputBits = // uint8_t
    {
        DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_UP,
        DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN,
        DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT,
        DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT,
        DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON,
        DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP,
        DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN,
        DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT,
        DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT,
        DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON,
        DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON
    };

    auto& mcp23017DeviceModel = deviceModels.GetSpecificTypedMcp23017DeviceModel();
    mcp23017DeviceModel.SetInputBits(inputBits);
    mcp23017DeviceModel.SetI2cAddress(DeviceSettings::I2C_ADDRESS_MCP23017);
    deviceModels.GetMcp23017DeviceModel().Initialize();

    deviceModels.GetSpecificTypedTm1637DeviceModelCentralPanel().SetNumberOfDigits(
        DeviceSettings::TM1637_CENTRAL_PANEL_NUMBER_OF_DIGITS);
    deviceModels.GetTm1637DeviceModelCentralPanel().Initialize();

    deviceModels.GetSpecificTypedTm1637DeviceModelPlayer1().SetNumberOfDigits(
        DeviceSettings::TM1637_PLAYERS_NUMBER_OF_DIGITS);
    deviceModels.GetTm1637DeviceModelPlayer1().Initialize();

    deviceModels.GetSpecificTypedTm1637DeviceModelPlayer2().SetNumberOfDigits(
        DeviceSettings::TM1637_PLAYERS_NUMBER_OF_DIGITS);
    deviceModels.GetTm1637DeviceModelPlayer2().Initialize();

    // TODO SD Init
    deviceModels.GetMicroSdCardDeviceModel().Initialize();
}

void Orchestrator::InitializeDevicesDrivers()
{
    Context& contextRef = *_context;
    DeviceDriversContext& deviceDriversContext = contextRef.GetDeviceDrivers();

    deviceDriversContext.GetI2cTypedI2cDeviceDriver().Initialize();

    auto& lcd2004DeviceDriver = static_cast<M60::I2c::Lcd2004DeviceDriver&>(
        contextRef.GetDeviceDrivers().GetLcd2004DeviceDriver());
    lcd2004DeviceDriver.Initialize();

    auto& mcp23017DeviceDriver = static_cast<M60::I2c::Mcp23017DeviceDriver&>(
        contextRef.GetDeviceDrivers().GetMcp23017DeviceDriver());
    mcp23017DeviceDriver.Initialize();

    deviceDriversContext.GetTm1637DeviceDriverCentralPanel().Initialize();

    deviceDriversContext.GetTm1637DeviceDriverPlayer1().Initialize();

    deviceDriversContext.GetTm1637DeviceDriverPlayer2().Initialize();

    deviceDriversContext.GetSpiTypedSpiDeviceDriver().Initialize();

    // DS3231 RTC.
    auto& ds3231DeviceDriver = contextRef.GetDeviceDrivers().GetSpecificTypedDs3231DeviceDriver();
    ds3231DeviceDriver.SetRtosTask(contextRef.GetTasks().GetI2cTask().GetRtosTask());
    contextRef.GetDeviceDrivers().GetDs3231DeviceDriver().Initialize();
}

void Orchestrator::InitializeTasks()
{
    Context& contextRef = *_context;

    auto& applicationsTask = contextRef.GetTasks().GetApplicationsTask();

    auto& i2cTask = contextRef.GetTasks().GetI2cTask();
    i2cTask.Initialize();

    auto& sevenSegmentsDisplaysTask = contextRef.GetTasks().GetSevenSegmentsDisplaysTask();
    sevenSegmentsDisplaysTask.Initialize();

    auto& spiTask = contextRef.GetTasks().GetSpiTask();
    spiTask.Initialize();

    auto& diagnosticsTask = contextRef.GetTasks().GetDiagnosticsTask();
    diagnosticsTask.Initialize();

    applicationsTask.Initialize();

    contextRef.GetPassiveBuzzerContext().Initialize();

    contextRef.GetLedStripsContext().Initialize();
}

void Orchestrator::StartTasks()
{
    _context->GetUtilities().GetLog().Entry(Types::ETaskId::System, "Orchestrator::StartTasks()");

    Context& contextRef = *_context;

    auto& applicationsTask = contextRef.GetTasks().GetApplicationsTask();
    applicationsTask.GetRtosTask().Start();

    auto& i2cTask = contextRef.GetTasks().GetI2cTask();
    i2cTask.GetRtosTask().Start();

    auto& sevenSegmentsDisplaysTask = contextRef.GetTasks().GetSevenSegmentsDisplaysTask();
    sevenSegmentsDisplaysTask.GetRtosTask().Start();

    auto& spiTask = contextRef.GetTasks().GetSpiTask();
    spiTask.GetRtosTask().Start();
        
    auto& diagnosticsTask = contextRef.GetTasks().GetDiagnosticsTask();
    diagnosticsTask.GetRtosTask().Start();

    contextRef.GetPassiveBuzzerContext().GetTask().GetRtosTask().Start();

    contextRef.GetLedStripsContext().GetTask().GetRtosTask().Start();

    _context->GetUtilities().GetLog().Exit(Types::ETaskId::System, "Orchestrator::StartTasks()");
}
