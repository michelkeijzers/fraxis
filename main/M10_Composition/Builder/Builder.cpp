#include "Builder.hpp"
#include "TasksBuilder.hpp"
#include "../Context/TaskDeviceDriversDelegatesContext.hpp"
#include "../../M00_System/Tasks/DiagnosticsTask.hpp"
#include "../../M00_System/Tasks/I2cTask.hpp"
#include "../../M00_System/Tasks/I2sTask.hpp"
#include "../../M00_System/Tasks/LedStripsTask.hpp"
#include "../../M00_System/Tasks/PassiveBuzzerTask.hpp"
#include "../../M00_System/Tasks/SevenSegmentsDisplaysTask.hpp"
#include "../../M00_System/Tasks/SpiTask.hpp"
#include "../../M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "../../M20_Applications/ApplicationsTask.hpp"
#include "../../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M30_Messages/I2s/I2sInputQueue.hpp"
#include "../../M30_Messages/I2s/I2sOutputQueue.hpp"
#include "../../M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../M30_Messages/DateTime/DateTimeInputQueue.hpp"
#include "../../M30_Messages/DateTime/DateTimeOutputQueue.hpp"
#include "../../M40_DomainModels/I2c/IoPins/Joystick.hpp"
#include "../../M40_DomainModels/I2c/IoPins/Led.hpp"
#include "../../M40_DomainModels/I2c/IoPins/IoPins.hpp"
#include "../../M40_DomainModels/I2c/IoPins/SystemButton.hpp"
#include "../../M40_DomainModels/I2c/I2cInputQueueWriter.hpp"
#include "../../M40_DomainModels/I2c/I2cOutputQueueReader.hpp"
#include "../../M40_DomainModels/LedStrips/LedStrips.hpp"
#include "../../M40_DomainModels/Spi/SpiInputQueueWriter.hpp"
#include "../../M40_DomainModels/Spi/SpiOutputQueueReader.hpp"
#include "../../M40_DomainModels/Spi/MicroSdCard/MicroSdCard.hpp"
#include "../../M40_DomainModels/I2s/I2sMicrophone/I2sMicrophone.hpp"
#include "../../M40_DomainModels/I2s/I2sDac/I2sDac.hpp"
#include "../../M40_DomainModels/PassiveBuzzer/PassiveBuzzer.hpp"
#include "../../M40_DomainModels/PassiveBuzzer/PassiveBuzzerQueueReader.hpp"
#include "../../M40_DomainModels/I2c/DateTime/DateTime.hpp"
#include "../../M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.hpp"
#include "../../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../M50_DeviceModels/I2s/I2sDeviceModel.hpp"
#include "../../M50_DeviceModels/I2s/Inmp1441/Inmp1441DeviceModel.hpp"
#include "../../M50_DeviceModels/I2s/Max53987a/Max53987aDeviceModel.hpp"
#include "../../M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.hpp"
#include "../../M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerTaskDeviceDriversDelegate.hpp"
#include "../../M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/Ws28xx/Ws2812Rmt.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../M81_RtosServices/Rtos/Rtos.hpp"
#include "../../M81_RtosServices/RtosTask/RtosTask.hpp"
#include "../../M90_Utilities/Algorithm/Algorithm.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include "../../M90_Utilities/Container/ContainerUtilities.hpp"
#include "../../M90_Utilities/Log/Log.hpp"
#include "../../M90_Utilities/String/StringUtilities.hpp"
#include "../../M90_Utilities/Time/TimeUtilities.hpp"
#include <memory>

namespace M80::Random
{
    class IRandom;
}

namespace M90
{
    namespace Algorithm
    {
        class IAlgorithm;
    }

    namespace Assert
    {
        class IAssert;
    }

    namespace Container
    {
        class IContainerUtilities;
    }

    namespace Log
    {
        class ILog;
    }

    namespace String
    {
        class IStringUtilities;
    }
}

Builder::Builder()
: 
    _context(nullptr) 
{
}

Context& Builder::GetContext() 
{
    return *_context; 
}

/// @brief Builds all (most) instances used. 
/// @remarks The build order is not the same as the module numbers. The build order is
/// - M90 Utilities
/// - M80 Services
/// - M00 System, Isolated instances (e.g. WatchDog and DiagnosticsManager)
/// - M30 Queues
/// - M50 Device Models (models are needed by M60 Device Drivers).
/// - M60 Device Drivers, except the task drivers delegates as some need M50 and/or M40.
/// - M40 Domain Models, models themselves
/// - M40 Domain Models, queue processors (depending on domain models)
/// - M60 Device Drivers, device drivers delegates. 
/// 
/// This module does not build:
/// - M20 Applications; these are built via the Orchestrator as the separate applications are built 
///   dynamically within M20.
/// - M10 Composition; this module, created by M00 Orchestrator.
/// - M00 Orchestrator, instantiates/uses this module.
void Builder::Build()
{
    _context = std::make_unique<Context>();

    BuildUtilitiesContext();

    auto& utilities = GetContext().GetUtilities();
    M90::Algorithm::IAlgorithm& algorithm = utilities.GetAlgorithm();
    M90::Assert::IAssert& assert = utilities.GetAssert();
    M90::Container::IContainerUtilities& containerUtilities = utilities.GetContainerUtilities();
    M90::Log::ILog& log = utilities.GetLog();
    M90::Math::IMathUtilities& mathUtilities = utilities.GetMathUtilities();
    M90::String::IStringUtilities& stringUtilities = utilities.GetStringUtilities();
    M90::Time::ITimeUtilities& timeUtilities = utilities.GetTimeUtilities();

    BuildServicesContext();

    BuildSystemContext(
        GetContext().GetServices().GetUart(),
        assert,
        stringUtilities,
        timeUtilities);

    // Queues are built before M60 as M60 makes use of queues.
    BuildQueuesContext(assert, log, stringUtilities);

    auto& servicesContext = GetContext().GetServices();
    M80::Random::IRandom& random = servicesContext.GetRandom();

    BuildDeviceModelsContext(assert, log, containerUtilities, stringUtilities);

    BuildDeviceDriversContext(assert, stringUtilities);

    BuildDomainModelsContext(
        assert,
        log,
        algorithm);

    BuildDomainModelsQueueProcessorsContext(
        GetContext().GetQueues().GetDiagnosticsQueue(),
        GetContext().GetSystemContext().GetWatchDog(),
        GetContext().GetSystemContext().GetDiagnosticsManager(),
        GetContext().GetQueues().GetI2cInputQueue(),
        GetContext().GetQueues().GetI2cOutputQueue(),
        GetContext().GetQueues().GetI2sInputQueue(),
        GetContext().GetQueues().GetI2sOutputQueue(),
        GetContext().GetQueues().GetLedStripsQueue(),
        GetContext().GetQueues().GetSevenSegmentsDisplaysQueue(),
        GetContext().GetQueues().GetSpiInputQueue(),
        GetContext().GetQueues().GetSpiOutputQueue(),
        GetContext().GetDomainModels().GetLcd2004(),
        GetContext().GetDomainModels().GetLedStrips(),
        GetContext().GetDomainModels().GetIoPins(),
        GetContext().GetDomainModels().GetI2sDac(),
        GetContext().GetDomainModels().GetI2sMicrophone(),
        GetContext().GetDomainModels().GetI2sMixer(),
        GetContext().GetDomainModels().GetTm1637CentralPanel(),
        GetContext().GetDomainModels().GetTm1637Player1(),
        GetContext().GetDomainModels().GetTm1637Player2(),
        GetContext().GetQueues().GetPassiveBuzzerQueue(),
        GetContext().GetDomainModels().GetPassiveBuzzer(),
        GetContext().GetDomainModels().GetMicroSdCard(),
        assert,
        log,
        stringUtilities);

    BuildTaskDeviceDriversDelegates(
        GetContext().GetDomainModelsQueueProcessorsContext().GetI2cInputQueueWriter(),
        GetContext().GetDomainModels().GetIoPins(),
        GetContext().GetDeviceModels().GetSpecificTypedMcp23017DeviceModel(),
        GetContext().GetDeviceDrivers().GetSpecificTypedLcd2004DeviceDriver(),
        GetContext().GetDeviceDrivers().GetSpecificTypedMcp23017DeviceDriver(),
        GetContext().GetDeviceDrivers().GetSpecificTypedTm1637DeviceDriverCentralPanel(),
        GetContext().GetDeviceDrivers().GetSpecificTypedTm1637DeviceDriverPlayer1(),
        GetContext().GetDeviceDrivers().GetSpecificTypedTm1637DeviceDriverPlayer2(),
        GetContext().GetDeviceDrivers().GetSpecificTypedWs28xxDeviceDriver(),
        assert,
        log,
        timeUtilities);

    TaskDeviceDriversDelegatesContext& taskDeviceDriversDelegatesContext = 
        GetContext().GetTaskDeviceDriversDelegates();
    DomainModelsQueueProcessorsContext& domainModelsQueueProcessorsContext = 
        GetContext().GetDomainModelsQueueProcessorsContext();

    BuildTasksContext(
        GetContext().GetSystemContext().GetWatchDog(),
        GetContext().GetDomainModelsQueueProcessorsContext().GetDiagnosticsQueueReader(),
        domainModelsQueueProcessorsContext.GetI2cOutputQueueReader(),
        domainModelsQueueProcessorsContext.GetI2sOutputQueueReader(),
        domainModelsQueueProcessorsContext.GetLedStripsQueueReader(),
        domainModelsQueueProcessorsContext.GetSevenSegmentsDisplaysQueueReader(),
        domainModelsQueueProcessorsContext.GetSpiOutputQueueReader(),
        domainModelsQueueProcessorsContext.GetPassiveBuzzerQueueReader(),
        taskDeviceDriversDelegatesContext.GetI2cTaskDeviceDriversDelegate(),
        taskDeviceDriversDelegatesContext.GetI2sTaskDeviceDriversDelegate(),
        taskDeviceDriversDelegatesContext.GetPassiveBuzzerTaskDeviceDriversDelegate(),
        taskDeviceDriversDelegatesContext.GetSevenSegmentsDisplaysTaskDeviceDriversDelegate(),
        taskDeviceDriversDelegatesContext.GetSpiTaskDeviceDriversDelegate(),
        taskDeviceDriversDelegatesContext.GetWs28xxTaskDeviceDriversDelegate(),
        random,
        GetContext().GetServices().GetUart(),
        assert,
        containerUtilities,
        log,
        mathUtilities,
        stringUtilities,
        timeUtilities);
}

void Builder::BuildUtilitiesContext()
{
    auto& utilities = GetContext().GetUtilities();
    utilities.SetAlgorithm(
        std::make_unique<M90::Algorithm::Algorithm>());

    // TimeUtilities needs to be made before Log as it is an input parameter for Assert.
    utilities.SetTimeUtilities(
        std::make_unique<M90::Time::TimeUtilities>());

    // Log needs to be made before Assert as it is an input parameter for Assert.
    utilities.SetLog(
        std::make_unique<M90::Log::Log>(utilities.GetTimeUtilities()));
    utilities.SetAssert(
        std::make_unique<M90::Assert::Assert>(utilities.GetLog()));

    utilities.SetContainerUtilities(
        std::make_unique<M90::Container::ContainerUtilities>());
    utilities.SetStringUtilities(
        std::make_unique<M90::String::StringUtilities>(utilities.GetAssert()));
}

void Builder::BuildDomainModelsContext(
    M90::Assert::IAssert &assert,
    M90::Log::ILog &log,
    M90::Algorithm::IAlgorithm &algorithm)
{
    auto &mcp23017DeviceModel =
        GetContext().GetDeviceModels().GetSpecificTypedMcp23017DeviceModel();

    M40::I2c::IoPins::JoystickArray joysticks =
    {
        std::make_unique<M40::I2c::Joystick>(mcp23017DeviceModel, Types::EJoystickId::Player1),
        std::make_unique<M40::I2c::Joystick>(mcp23017DeviceModel, Types::EJoystickId::Player2)
    };
    GetContext().GetDomainModels().SetJoysticks(joysticks);

    M40::I2c::IoPins::LedArray leds =
    {
        std::make_unique<M40::I2c::Led>(assert, mcp23017DeviceModel, Types::ELedId::Player1),
        std::make_unique<M40::I2c::Led>(assert, mcp23017DeviceModel, Types::ELedId::Player2),
        std::make_unique<M40::I2c::Led>(assert, mcp23017DeviceModel, Types::ELedId::PlayPause),
        std::make_unique<M40::I2c::Led>(assert, mcp23017DeviceModel, Types::ELedId::Select),
        std::make_unique<M40::I2c::Led>(assert, mcp23017DeviceModel, Types::ELedId::Setup)
    };

    GetContext().GetDomainModels().SetLeds(leds);

    GetContext().GetDomainModels().SetSystemButton(
        std::make_unique<M40::I2c::SystemButton>(mcp23017DeviceModel));

    GetContext().GetDomainModels().SetIoPins(
        std::make_unique<M40::I2c::IoPins>(
            GetContext().GetDeviceModels().GetSpecificTypedMcp23017DeviceModel(),
            GetContext().GetDeviceModels().GetMcp23017DeviceModel(),
            GetContext().GetDomainModels().GetJoysticks(),
            GetContext().GetDomainModels().GetLeds(),
            GetContext().GetDomainModels().GetSystemButton(),
            assert,
            log));

    GetContext().GetDomainModels().SetLcd2004(
        std::make_unique<M40::I2c::Lcd2004>(
            GetContext().GetDeviceModels().GetSpecificTypedLcd2004DeviceModel(),
            GetContext().GetDeviceModels().GetLcd2004DeviceModel(),
            assert, 
            log));

     GetContext().GetDomainModels().SetTm1637CentralPanel(
         std::make_unique<M40::SevenSegmentsDisplays::Tm1637>(
            GetContext().GetDeviceModels().GetSpecificTypedTm1637DeviceModelCentralPanel(),
            GetContext().GetDeviceModels().GetTm1637DeviceModelCentralPanel(),
            assert, 
            log));

     GetContext().GetDomainModels().SetTm1637Player1(
        std::make_unique<M40::SevenSegmentsDisplays::Tm1637>(
            GetContext().GetDeviceModels().GetSpecificTypedTm1637DeviceModelPlayer1(),
            GetContext().GetDeviceModels().GetTm1637DeviceModelPlayer1(),
            assert,
            log));

     GetContext().GetDomainModels().SetTm1637Player2(
        std::make_unique<M40::SevenSegmentsDisplays::Tm1637>(
            GetContext().GetDeviceModels().GetSpecificTypedTm1637DeviceModelPlayer2(),
            GetContext().GetDeviceModels().GetTm1637DeviceModelPlayer2(),
            assert, 
            log));

    GetContext().GetDomainModels().SetLedStrips(
        std::make_unique<M40::LedStrips::LedStrips>(
            GetContext().GetDeviceModels().GetSpecificTypedWs28xxDeviceModel(),
            GetContext().GetDeviceModels().GetWs28xxDeviceModel(),
            assert, 
            log, 
            algorithm));

    GetContext().GetDomainModels().SetMicroSdCard(
        std::make_unique<M40::Spi::MicroSdCard>(
            GetContext().GetDeviceModels().GetSpecificTypedMicroSdCardDeviceModel(),
            GetContext().GetDeviceModels().GetMicroSdCardDeviceModel(),
            assert,
            log));

    GetContext().GetDomainModels().SetI2sDac(
        std::make_unique<M40::I2s::I2sDac>(
            GetContext().GetDeviceModels().GetSpecificTypedMax53987aDeviceModel(),
            GetContext().GetDeviceModels().GetMax53987aDeviceModel(),
            assert, 
            log));

    GetContext().GetDomainModels().SetI2sMicrophone(
        std::make_unique<M40::I2s::I2sMicrophone>(
            GetContext().GetDeviceModels().GetSpecificTypedInmp1441DeviceModel(),
            GetContext().GetDeviceModels().GetInmp1441DeviceModel(),
            assert, 
            log));

    GetContext().GetDomainModels().SetI2sMixer(
        std::make_unique<M40::I2s::I2sMixer>());

    GetContext().GetDomainModels().SetPassiveBuzzer(
        std::make_unique<M40::PassiveBuzzer::PassiveBuzzer>(
            GetContext().GetDeviceModels().GetSpecificTypedPassiveBuzzerDeviceModel(),
            GetContext().GetDeviceModels().GetPassiveBuzzerDeviceModel(),
            assert, 
            log));

    GetContext().GetDomainModels().SetDateTime(
        std::make_unique<M40::I2c::DateTime>(
            GetContext().GetDeviceModels().GetSpecificTypedDs3231DeviceModel(),
            GetContext().GetDeviceModels().GetDs3231DeviceModel(),
            assert,
            log));
}

void Builder::BuildDomainModelsQueueProcessorsContext(
    DiagnosticsQueue& diagnosticsQueue,
    WatchDog& watchDog,
    DiagnosticsManager& diagnosticsManager,
    I2cInputQueue& i2cInputQueue,
    I2cOutputQueue& i2cOutputQueue,
    I2sInputQueue& i2sInputQueue,
    I2sOutputQueue& i2sOutputQueue,
    LedStripsQueue& ledStripsQueue,
    SevenSegmentsDisplaysQueue& sevenSegmentsDisplaysQueue,
    SpiInputQueue& spiInputQueue,
    SpiOutputQueue& spiOutputQueue,
    M40::I2c::Lcd2004& lcd2004,
    M40::LedStrips::LedStrips& ledStrips,
    M40::I2c::IoPins& ioPins,
    M40::I2s::I2sDac& i2sDac,
    M40::I2s::I2sMicrophone& i2sMicrophone,
    M40::I2s::I2sMixer& i2sMixer,
    M40::SevenSegmentsDisplays::Tm1637& tm1637CentralPanel,
    M40::SevenSegmentsDisplays::Tm1637 &tm1637Player1,
    M40::SevenSegmentsDisplays::Tm1637 &tm1637Player2,
    PassiveBuzzerQueue& passiveBuzzerQueue,
    M40::PassiveBuzzer::PassiveBuzzer& passiveBuzzer,
    M40::Spi::MicroSdCard& microSdCard,
    M90::Assert::IAssert& assert,
    M90::Log::ILog& log,
    M90::String::IStringUtilities& stringUtilities)
{
    GetContext().GetDomainModelsQueueProcessorsContext().Set(
        std::make_unique<DiagnosticsQueueReader>(
            diagnosticsQueue,
            watchDog,
            diagnosticsManager,
            assert,
            log,
            stringUtilities),
        std::make_unique<M40::PassiveBuzzer::PassiveBuzzerQueueReader>(
            passiveBuzzerQueue,
            passiveBuzzer,
            assert,
            log,
            stringUtilities),
        std::make_unique<M40::I2c::I2cInputQueueWriter>(
            assert,
            log,
            stringUtilities,
            i2cInputQueue,
            ioPins),
        std::make_unique<M40::I2c::I2cOutputQueueReader>(
            assert,
            log,
            stringUtilities,
            i2cOutputQueue,
            lcd2004,
            ioPins),
        std::make_unique<M40::I2s::I2sInputQueueWriter>(
            i2sInputQueue,
            i2sDac,
            i2sMicrophone,
            i2sMixer,
            assert,
            log,
            stringUtilities),
        std::make_unique<M40::I2s::I2sOutputQueueReader>(
            i2sOutputQueue,
            i2sDac,
            i2sMicrophone,
            i2sMixer,
            assert,
            log,
            stringUtilities),
        std::make_unique<M40::LedStrips::LedStripsQueueReader>(
            assert,
            log,
            stringUtilities,
            ledStripsQueue,
            ledStrips),
        std::make_unique<M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader>(
            assert,
            log,
            stringUtilities,
            sevenSegmentsDisplaysQueue,
            tm1637CentralPanel,
            tm1637Player1,
            tm1637Player2),
        std::make_unique<M40::Spi::SpiInputQueueWriter>(
            assert,
            log,
            stringUtilities,
            spiInputQueue,
            microSdCard),
        std::make_unique<M40::Spi::SpiOutputQueueReader>(
            assert,
            log,
            stringUtilities,
            spiOutputQueue,
            microSdCard)
    );
}

void Builder::BuildTaskDeviceDriversDelegates(
    M40::I2c::I2cInputQueueWriter& i2cInputQueueWriter, 
    M40::I2c::IoPins& ioPins,
    M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
    M60::I2c::ILcd2004DeviceDriver& lcd2004DeviceDriver,
    M60::I2c::IMcp23017DeviceDriver& mcp23017DeviceDriver,
    M60::SevenSegmentsDisplays::ITm1637DeviceDriver& tm1637CentralPanel,
    M60::SevenSegmentsDisplays::ITm1637DeviceDriver& tm1637Player1,
    M60::SevenSegmentsDisplays::ITm1637DeviceDriver& tm1637Player2,
    M60::Ws28xx::IWs28xxDeviceDriver& ws28xxDeviceDriver,
    M90::Assert::IAssert& assert,
    M90::Log::ILog& log,
    M90::Time::ITimeUtilities& timeUtilities)
{
    GetContext().GetTaskDeviceDriversDelegates().Set(
        std::make_unique<M60::I2c::I2cTaskDeviceDriversDelegate>(
            i2cInputQueueWriter,
            ioPins,
            mcp23017DeviceModel,
            lcd2004DeviceDriver,
            mcp23017DeviceDriver,
            assert,
            log,
            timeUtilities),
        std::make_unique<M60::I2s::I2sTaskDeviceDriversDelegate>(
            assert,
            log),
        std::make_unique<M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate>(
            assert,
            log),
        std::make_unique<
            M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate>(
                tm1637CentralPanel,
                tm1637Player1,
                tm1637Player2,
                assert,
                log,
                timeUtilities),
        std::make_unique<M60::Spi::SpiTaskDeviceDriversDelegate>(
            assert,
            log),
        std::make_unique<M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate>(
            ws28xxDeviceDriver,
            assert,
            log));
}

void Builder::BuildDeviceModelsContext(
    M90::Assert::IAssert& assert,
    M90::Log::ILog& log,
    M90::Container::IContainerUtilities& containerUtilities,
    M90::String::IStringUtilities& stringUtilities)
{
    GetContext().GetDeviceModels().Set(
        std::make_unique<M50::I2c::Lcd2004DeviceModel>(
            assert,
            log, 
            containerUtilities,
            stringUtilities),
        std::make_unique<M50::I2c::Mcp23017DeviceModel>(assert, log, stringUtilities),
        std::make_unique<M50::SevenSegmentsDisplays::Tm1637DeviceModel>(
            assert, 
            log, 
            stringUtilities),
        std::make_unique<M50::SevenSegmentsDisplays::Tm1637DeviceModel>(
            assert, 
            log, 
            stringUtilities),
        std::make_unique<M50::SevenSegmentsDisplays::Tm1637DeviceModel>(
            assert, 
            log, 
            stringUtilities),
        std::make_unique<M50::Ws28xx::Ws28xxDeviceModel>(assert, log, stringUtilities),
        std::make_unique<M50::Spi::MicroSdCardDeviceModel>(assert, log, stringUtilities),
        std::make_unique<M50::I2s::I2sDeviceModel>(assert, log, stringUtilities),
        std::make_unique<M50::I2s::Inmp1441DeviceModel>(assert, log, stringUtilities),
        std::make_unique<M50::I2s::Max53987aDeviceModel>(assert, log, stringUtilities),
        std::make_unique<M50::PassiveBuzzer::PassiveBuzzerDeviceModel>(
            assert, log, stringUtilities),
        std::make_unique<M50::I2c::Ds3231DeviceModel>(
            GetContext().GetDeviceDrivers().GetSpecificTypedDs3231DeviceDriver(), 
            assert, 
            log, 
            stringUtilities));
}

void Builder::BuildDeviceDriversContext(
    M90::Assert::IAssert& assert,
    M90::String::IStringUtilities& stringUtilities)
{
    auto& deviceDriversContext = GetContext().GetDeviceDrivers();

    // I2C.
    deviceDriversContext.SetI2cDeviceDriver(
        std::make_unique<M60::I2c::I2cDeviceDriver>(
            DeviceSettings::I2C_PORT, 
            DeviceSettings::PIN_I2C_SDA,
            DeviceSettings::PIN_I2C_SCL,
            DeviceSettings::I2C_FREQUENCY,
            GetContext().GetServices().GetI2c(),
            assert));

    auto& i2cDeviceDriver = GetContext().GetDeviceDrivers().GetI2cTypedI2cDeviceDriver();
    deviceDriversContext.SetLcd2004DeviceDriver(
        std::make_unique<M60::I2c::Lcd2004DeviceDriver>(
            GetContext().GetDeviceModels().GetLcd2004DeviceModel(),
            GetContext().GetDeviceModels().GetSpecificTypedLcd2004DeviceModel(),
            i2cDeviceDriver,
            assert, 
            stringUtilities));

    deviceDriversContext.SetMcp23017DeviceDriver(
        std::make_unique<M60::I2c::Mcp23017DeviceDriver>(
            GetContext().GetDeviceModels().GetMcp23017DeviceModel(),
            GetContext().GetDeviceModels().GetSpecificTypedMcp23017DeviceModel(),
            i2cDeviceDriver,
            true,
            DeviceSettings::PIN_MCP23017_INTERRUPT, 
            GetContext().GetServices().GetGpio(), 
            assert, 
            stringUtilities));

    // Seven Segments Displays.
    M80::Gpio::IGpio& gpio = GetContext().GetServices().GetGpio();
    deviceDriversContext.SetTm1637CentralPanelDeviceDriver(
        std::make_unique<M60::SevenSegmentsDisplays::Tm1637DeviceDriver>(
            GetContext().GetDeviceModels().GetTm1637DeviceModelCentralPanel(),
            GetContext().GetDeviceModels().GetSpecificTypedTm1637DeviceModelCentralPanel(),
            DeviceSettings::PIN_TM1637_CENTRAL_PANEL_DATA, 
            DeviceSettings::PIN_TM1637_CLOCK,
            gpio, 
            assert,
            stringUtilities));
    
    deviceDriversContext.SetTm1637Player1DeviceDriver(
        std::make_unique<M60::SevenSegmentsDisplays::Tm1637DeviceDriver>(
            GetContext().GetDeviceModels().GetTm1637DeviceModelPlayer1(),
            GetContext().GetDeviceModels().GetSpecificTypedTm1637DeviceModelPlayer1(),
            DeviceSettings::PIN_TM1637_PLAYER_1_DATA,
            DeviceSettings::PIN_TM1637_CLOCK,
            gpio,
            assert,
            stringUtilities));
    
    deviceDriversContext.SetTm1637Player2DeviceDriver(
        std::make_unique<M60::SevenSegmentsDisplays::Tm1637DeviceDriver>(
            GetContext().GetDeviceModels().GetTm1637DeviceModelPlayer2(),
            GetContext().GetDeviceModels().GetSpecificTypedTm1637DeviceModelPlayer2(),
            DeviceSettings::PIN_TM1637_PLAYER_2_DATA,
            DeviceSettings::PIN_TM1637_CLOCK,
            gpio,
            assert,
            stringUtilities));

    // WS28xx.
    uint16_t numberOfLeds = M40::LedStrips::LedStrips::NUMBER_OF_LEDS;
    
    deviceDriversContext.SetWs2812Rmt(
        std::make_unique<M60::Ws28xx::Ws2812Rmt>(
            assert,
            DeviceSettings::PIN_WS2812_DATA,
            numberOfLeds,
            GetContext().GetServices().GetRmt()));
    
    deviceDriversContext.SetWs28xxDeviceDriver(
        std::make_unique<M60::Ws28xx::Ws28xxDeviceDriver>(
            GetContext().GetDeviceModels().GetWs28xxDeviceModel(),
            GetContext().GetDeviceModels().GetSpecificTypedWs28xxDeviceModel(),
            numberOfLeds, 
            GetContext().GetDeviceDrivers().GetWs2812Rmt(),
            assert,
            stringUtilities));

    // SPI.
    deviceDriversContext.SetSpiDeviceDriver(
        std::make_unique<M60::Spi::SpiDeviceDriver>(
            DeviceSettings::SPI_PORT,
            DeviceSettings::SPI_MOSI_PIN,
            DeviceSettings::SPI_MISO_PIN,
            DeviceSettings::SPI_SCLK_PIN,
            DeviceSettings::SPI_FREQUENCY,
            GetContext().GetServices().GetSpi(),
            assert));

    deviceDriversContext.SetMicroSdCardDeviceDriver(
        std::make_unique<M60::Spi::MicroSdCardDeviceDriver>(
            GetContext().GetDeviceModels().GetMicroSdCardDeviceModel(),
            GetContext().GetDeviceModels().GetSpecificTypedMicroSdCardDeviceModel(),
            GetContext().GetDeviceDrivers().GetSpiTypedSpiDeviceDriver(),
            assert, 
            stringUtilities));
    
    // I2S.
    deviceDriversContext.SetI2sDeviceDriver(
        std::make_unique<M60::I2s::I2sDeviceDriver>(assert));
    
    deviceDriversContext.SetInmp1441DeviceDriver(
        std::make_unique<M60::I2s::Inmp1441DeviceDriver>(
            GetContext().GetDeviceModels().GetSpecificTypedInmp1441DeviceModel(),
            assert));
    
    deviceDriversContext.SetMax53987aDeviceDriver(
        std::make_unique<M60::I2s::Max53987aDeviceDriver>(
            GetContext().GetDeviceModels().GetSpecificTypedMax53987aDeviceModel(),
            assert));
    
    // Passive buzzer.
    deviceDriversContext.SetPassiveBuzzerDeviceDriver(
        std::make_unique<M60::PassiveBuzzer::PassiveBuzzerDeviceDriver>(
            GetContext().GetDeviceModels().GetPassiveBuzzerDeviceModel(),
            GetContext().GetDeviceModels().GetSpecificTypedPassiveBuzzerDeviceModel(),
            assert, 
            stringUtilities));

    // DS3231 RTC.
    deviceDriversContext.SetDs3231DeviceDriver(
        std::make_unique<M60::I2c::Ds3231DeviceDriver>(
            DeviceSettings::I2C_ADDRESS_DS3231,
            GetContext().GetDeviceModels().GetDs3231DeviceModel(),
            GetContext().GetDeviceModels().GetSpecificTypedDs3231DeviceModel(),
            i2cDeviceDriver,
            assert,
            GetContext().GetUtilities().GetLog(),
            stringUtilities));
}

void Builder::BuildQueuesContext(
    M90::Assert::IAssert& assert,
    M90::Log::ILog& log,
    M90::String::IStringUtilities& stringUtilities)
{
    auto i2cInputQueue = std::make_unique<I2cInputQueue>();
    auto i2cOutputQueue = std::make_unique<I2cOutputQueue>();
    auto spiInputQueue = std::make_unique<SpiInputQueue>();
    auto spiOutputQueue = std::make_unique<SpiOutputQueue>();
    auto ledStripsQueue = std::make_unique<LedStripsQueue>();
    auto diagnosticsQueue = std::make_unique<DiagnosticsQueue>();
    auto i2sInputQueue = std::make_unique<I2sInputQueue>();
    auto i2sOutputQueue = std::make_unique<I2sOutputQueue>();
    auto passiveBuzzerQueue = std::make_unique<PassiveBuzzerQueue>();
    auto sevenSegmentsDisplaysQueue = std::make_unique<SevenSegmentsDisplaysQueue>();

    ServicesContext& servicesContext = GetContext().GetServices();
    auto dateTimeInputQueue = std::make_unique<M30::DateTime::DateTimeInputQueue>();
    auto dateTimeOutputQueue = std::make_unique<M30::DateTime::DateTimeOutputQueue>();
    auto* i2cInputRtosQueue  = servicesContext.GetRtos().CreateQueue(
        I2cInputQueue::MESSAGE_QUEUE_LENGTH,
        I2cInputQueue::MESSAGE_QUEUE_ITEM_SIZE);
    auto* i2cOutputRtosQueue = servicesContext.GetRtos().CreateQueue(
        I2cOutputQueue::MESSAGE_QUEUE_LENGTH, 
        I2cOutputQueue::MESSAGE_QUEUE_ITEM_SIZE);
    auto* spiInputRtosQueue = servicesContext.GetRtos().CreateQueue(
        SpiInputQueue::MESSAGE_QUEUE_LENGTH, 
        SpiInputQueue::MESSAGE_QUEUE_ITEM_SIZE);
    auto* spiOutputRtosQueue = servicesContext.GetRtos().CreateQueue(
        SpiOutputQueue::MESSAGE_QUEUE_LENGTH, 
        SpiOutputQueue::MESSAGE_QUEUE_ITEM_SIZE);
    auto* ledStripsRtosQueue = servicesContext.GetRtos().CreateQueue(
        LedStripsQueue::MESSAGE_QUEUE_LENGTH, 
        LedStripsQueue::MESSAGE_QUEUE_ITEM_SIZE);
    auto* diagnosticsRtosQueue = servicesContext.GetRtos().CreateQueue(
        DiagnosticsQueue::MESSAGE_QUEUE_LENGTH,
        DiagnosticsQueue::MESSAGE_QUEUE_ITEM_SIZE);
    auto* i2sInputRtosQueue = servicesContext.GetRtos().CreateQueue(
        I2sInputQueue::MESSAGE_QUEUE_LENGTH, 
        I2sInputQueue::MESSAGE_QUEUE_ITEM_SIZE);
    auto* i2sOutputRtosQueue = servicesContext.GetRtos().CreateQueue(
        I2sOutputQueue::MESSAGE_QUEUE_LENGTH, 
        I2sOutputQueue::MESSAGE_QUEUE_ITEM_SIZE);
    auto* dateTimeInputRtosQueue = servicesContext.GetRtos().CreateQueue(
        M30::DateTime::DateTimeInputQueue::MESSAGE_QUEUE_LENGTH,
        M30::DateTime::DateTimeInputQueue::MESSAGE_QUEUE_ITEM_SIZE);
    auto* dateTimeOutputRtosQueue = servicesContext.GetRtos().CreateQueue(
        M30::DateTime::DateTimeOutputQueue::MESSAGE_QUEUE_LENGTH,
        M30::DateTime::DateTimeOutputQueue::MESSAGE_QUEUE_ITEM_SIZE);
    auto* passiveBuzzerRtosQueue = servicesContext.GetRtos().CreateQueue(
        PassiveBuzzerQueue::MESSAGE_QUEUE_LENGTH, 
        PassiveBuzzerQueue::MESSAGE_QUEUE_ITEM_SIZE);
    auto* sevenSegmentsDisplaysRtosQueue = servicesContext.GetRtos().CreateQueue(
        SevenSegmentsDisplaysQueue::MESSAGE_QUEUE_LENGTH,
        SevenSegmentsDisplaysQueue::MESSAGE_QUEUE_ITEM_SIZE);

    i2cInputQueue->SetRtosQueue(*i2cInputRtosQueue);
    i2cOutputQueue->SetRtosQueue(*i2cOutputRtosQueue);
    spiInputQueue->SetRtosQueue(*spiInputRtosQueue);
    spiOutputQueue->SetRtosQueue(*spiOutputRtosQueue);
    ledStripsQueue->SetRtosQueue(*ledStripsRtosQueue);
    diagnosticsQueue->SetRtosQueue(*diagnosticsRtosQueue);
    i2sInputQueue->SetRtosQueue(*i2sInputRtosQueue);
    i2sOutputQueue->SetRtosQueue(*i2sOutputRtosQueue);
    dateTimeInputQueue->SetRtosQueue(*dateTimeInputRtosQueue);
    dateTimeOutputQueue->SetRtosQueue(*dateTimeOutputRtosQueue);
    passiveBuzzerQueue->SetRtosQueue(*passiveBuzzerRtosQueue);
    sevenSegmentsDisplaysQueue->SetRtosQueue(*sevenSegmentsDisplaysRtosQueue);

    auto diagnosticsQueueWriter = std::make_unique<DiagnosticsQueueWriter>(
        *diagnosticsQueue, assert, log, stringUtilities);

    GetContext().GetQueues().Set(
        std::move(i2cInputQueue),
        std::move(i2cOutputQueue),
        std::move(i2sInputQueue),
        std::move(i2sOutputQueue),
        std::move(spiInputQueue),
        std::move(spiOutputQueue),
        std::move(ledStripsQueue),
        std::move(diagnosticsQueue),
        std::move(diagnosticsQueueWriter),
        std::move(passiveBuzzerQueue),
        std::move(sevenSegmentsDisplaysQueue),
        std::move(dateTimeInputQueue),
        std::move(dateTimeOutputQueue));
}

void Builder::BuildTasksContext(
    WatchDog& watchDog,
    DiagnosticsQueueReader& diagnosticsQueueReader,
    M40::I2c::I2cOutputQueueReader& i2cOutputQueueReader,
    M40::I2s::I2sOutputQueueReader& i2sOutputQueueReader,
    M40::LedStrips::LedStripsQueueReader& ledStripsQueueReader,
    M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader&
        sevenSegementsDisplaysQueueReader,
    M40::Spi::SpiOutputQueueReader& spiOutputQueueReader,
    M40::PassiveBuzzer::PassiveBuzzerQueueReader& passiveBuzzerQueueReader,
    M60::I2c::I2cTaskDeviceDriversDelegate& i2cTaskDeviceDriversDelegate,
    M60::I2s::I2sTaskDeviceDriversDelegate& i2sTaskDeviceDriversDelegate,
    M60::PassiveBuzzer::PassiveBuzzerTaskDeviceDriversDelegate&
        passiveBuzzerTaskDeviceDriversDelegate,
    M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate& 
        sevenSegmentsDisplaysTaskDeviceDriversDelegate,
    M60::Spi::SpiTaskDeviceDriversDelegate& spiTaskDeviceDriversDelegate,
    M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate& ws28xxTaskDeviceDriversDelegate,
    M80::Random::IRandom& random,
    M80::Uart::IUart& uart,
    M90::Assert::IAssert& assert,
    M90::Container::IContainerUtilities& containerUtilities,
    M90::Log::ILog& log,
    M90::Math::IMathUtilities& mathUtilities,
    M90::String::IStringUtilities& stringUtilities,
    M90::Time::ITimeUtilities& timeUtilities)
{
    TasksBuilder tasksBuilder(GetContext());

    tasksBuilder.BuildTasksContext(
        watchDog, 
        diagnosticsQueueReader,
        i2cOutputQueueReader,
        i2sOutputQueueReader,
        ledStripsQueueReader,
        passiveBuzzerQueueReader,
        sevenSegementsDisplaysQueueReader,
        spiOutputQueueReader,
        i2cTaskDeviceDriversDelegate,
        i2sTaskDeviceDriversDelegate,
        passiveBuzzerTaskDeviceDriversDelegate,
        sevenSegmentsDisplaysTaskDeviceDriversDelegate,
        spiTaskDeviceDriversDelegate,
        ws28xxTaskDeviceDriversDelegate,
        random,
        uart,
        assert,
        containerUtilities,
        log,
        mathUtilities,
        stringUtilities,
        timeUtilities);
}
void Builder::BuildSystemContext(
    M80::Uart::IUart& uart, 
    M90::Assert::IAssert& assert,
    M90::String::IStringUtilities& stringUtilities,
    M90::Time::ITimeUtilities& timeUtilities)
{
    auto diagnosticsManager = std::make_unique<DiagnosticsManager>(uart, assert, stringUtilities);
    auto watchDog = std::make_unique<WatchDog>(*diagnosticsManager, timeUtilities);

    GetContext().GetSystemContext().Set(
        std::move(watchDog),
        std::move(diagnosticsManager));
}
