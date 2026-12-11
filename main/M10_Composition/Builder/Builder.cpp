#include "Builder.hpp"
#include "TasksBuilder.hpp"
#include "DiagnosticsTask/DiagnosticsTaskBuilder.hpp"
#include "LedStripsTask/LedStripsTaskBuilder.hpp"
#include "PassiveBuzzerTask/PassiveBuzzerTaskBuilder.hpp"
#include "SevenSegmentsDisplaysTask/SevenSegmentsDisplaysTaskBuilder.hpp"
#include "../Context/TaskDeviceDriversDelegatesContext.hpp"
#include "../../M00_System/Tasks/I2cTask.hpp"
#include "../../M00_System/Tasks/SpiTask.hpp"
#include "../../M20_Applications/ApplicationsTask.hpp"
#include "../../M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M30_Messages/DateTime/DateTimeInputQueue.hpp"
#include "../../M30_Messages/DateTime/DateTimeOutputQueue.hpp"
#include "../../M40_DomainModels/I2c/IoPins/Joystick.hpp"
#include "../../M40_DomainModels/I2c/IoPins/Led.hpp"
#include "../../M40_DomainModels/I2c/IoPins/IoPins.hpp"
#include "../../M40_DomainModels/I2c/IoPins/SystemButton.hpp"
#include "../../M40_DomainModels/I2c/I2cInputQueueWriter.hpp"
#include "../../M40_DomainModels/I2c/I2cOutputQueueReader.hpp"
#include "../../M40_DomainModels/Spi/SpiInputQueueWriter.hpp"
#include "../../M40_DomainModels/Spi/SpiOutputQueueReader.hpp"
#include "../../M40_DomainModels/Spi/MicroSdCard/MicroSdCard.hpp"
#include "../../M40_DomainModels/I2c/DateTime/DateTime.hpp"
#include "../../M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.hpp"
#include "../../M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"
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

    DiagnosticsTaskBuilder diagnosticsTaskBuilder;
    diagnosticsTaskBuilder.Build(
        GetContext().GetServices().GetRtos(),
        GetContext().GetDiagnosticsContext(),
        GetContext().GetDiagnosticsContext().GetWatchDog(),
        assert,
        log,
        stringUtilities, 
        timeUtilities);

    LedStripsTaskBuilder ledStripsTaskBuilder;
    ledStripsTaskBuilder.Build(
        GetContext().GetServices().GetRtos(),
        GetContext().GetServices().GetRmt(),
        GetContext().GetLedStripsContext(), 
        GetContext().GetDiagnosticsContext().GetWatchDog(),
        algorithm,
        assert,
        log,
        stringUtilities);

    PassiveBuzzerTaskBuilder passiveBuzzerTaskBuilder;
    passiveBuzzerTaskBuilder.Build(
        GetContext().GetServices().GetRtos(),
        GetContext().GetPassiveBuzzerContext(),
        GetContext().GetDiagnosticsContext().GetWatchDog(),
        assert,
        log,
        stringUtilities);

    SevenSegmentsDisplaysTaskBuilder sevenSegmentsDisplaysTaskBuilder;
    sevenSegmentsDisplaysTaskBuilder.Build(
        GetContext().GetServices().GetRtos(),
        GetContext().GetSevenSegmentsDisplaysContext(),
        GetContext().GetDiagnosticsContext().GetWatchDog(),
        GetContext().GetServices().GetGpio(),
        assert,
        log,
        stringUtilities, 
        timeUtilities);

    // Queues are built before M60 as M60 makes use of queues.
    BuildQueuesContext();

    auto& servicesContext = GetContext().GetServices();
    M80::Random::IRandom& random = servicesContext.GetRandom();

    BuildDeviceModelsContext(assert, log, containerUtilities, stringUtilities);

    BuildDeviceDriversContext(assert, stringUtilities);

    BuildDomainModelsContext(
        assert,
        log);

    BuildDomainModelsQueueProcessorsContext(
        GetContext().GetQueues().GetI2cInputQueue(),
        GetContext().GetQueues().GetI2cOutputQueue(),
        GetContext().GetQueues().GetSpiInputQueue(),
        GetContext().GetQueues().GetSpiOutputQueue(),
        GetContext().GetDomainModels().GetLcd2004(),
        GetContext().GetDomainModels().GetIoPins(),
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
        assert,
        log,
        timeUtilities);

    TaskDeviceDriversDelegatesContext& taskDeviceDriversDelegatesContext = 
        GetContext().GetTaskDeviceDriversDelegates();
    DomainModelsQueueProcessorsContext& domainModelsQueueProcessorsContext = 
        GetContext().GetDomainModelsQueueProcessorsContext();

    BuildTasksContext(
        domainModelsQueueProcessorsContext.GetI2cOutputQueueReader(),
        domainModelsQueueProcessorsContext.GetSpiOutputQueueReader(),
        taskDeviceDriversDelegatesContext.GetI2cTaskDeviceDriversDelegate(),
        taskDeviceDriversDelegatesContext.GetSpiTaskDeviceDriversDelegate(),
        random,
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
    M90::Log::ILog &log)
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

    GetContext().GetDomainModels().SetMicroSdCard(
        std::make_unique<M40::Spi::MicroSdCard>(
            GetContext().GetDeviceModels().GetSpecificTypedMicroSdCardDeviceModel(),
            GetContext().GetDeviceModels().GetMicroSdCardDeviceModel(),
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
    I2cInputQueue& i2cInputQueue,
    I2cOutputQueue& i2cOutputQueue,
    SpiInputQueue& spiInputQueue,
    SpiOutputQueue& spiOutputQueue,
    M40::I2c::Lcd2004& lcd2004,
    M40::I2c::IoPins& ioPins,
    M40::Spi::MicroSdCard& microSdCard,
    M90::Assert::IAssert& assert,
    M90::Log::ILog& log,
    M90::String::IStringUtilities& stringUtilities)
{
    GetContext().GetDomainModelsQueueProcessorsContext().Set(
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
        std::make_unique<M60::Spi::SpiTaskDeviceDriversDelegate>(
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
        std::make_unique<M50::Spi::MicroSdCardDeviceModel>(assert, log, stringUtilities),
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

void Builder::BuildQueuesContext()
{
    auto i2cInputQueue = std::make_unique<I2cInputQueue>();
    auto i2cOutputQueue = std::make_unique<I2cOutputQueue>();
    auto spiInputQueue = std::make_unique<SpiInputQueue>();
    auto spiOutputQueue = std::make_unique<SpiOutputQueue>();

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
    auto* dateTimeInputRtosQueue = servicesContext.GetRtos().CreateQueue(
        M30::DateTime::DateTimeInputQueue::MESSAGE_QUEUE_LENGTH,
        M30::DateTime::DateTimeInputQueue::MESSAGE_QUEUE_ITEM_SIZE);
    auto* dateTimeOutputRtosQueue = servicesContext.GetRtos().CreateQueue(
        M30::DateTime::DateTimeOutputQueue::MESSAGE_QUEUE_LENGTH,
        M30::DateTime::DateTimeOutputQueue::MESSAGE_QUEUE_ITEM_SIZE);

    i2cInputQueue->SetRtosQueue(*i2cInputRtosQueue);
    i2cOutputQueue->SetRtosQueue(*i2cOutputRtosQueue);
    spiInputQueue->SetRtosQueue(*spiInputRtosQueue);
    spiOutputQueue->SetRtosQueue(*spiOutputRtosQueue);
    dateTimeInputQueue->SetRtosQueue(*dateTimeInputRtosQueue);
    dateTimeOutputQueue->SetRtosQueue(*dateTimeOutputRtosQueue);

    GetContext().GetQueues().Set(
        std::move(i2cInputQueue),
        std::move(i2cOutputQueue),
        std::move(spiInputQueue),
        std::move(spiOutputQueue),
        std::move(dateTimeInputQueue),
        std::move(dateTimeOutputQueue));
}

void Builder::BuildTasksContext(
    M40::I2c::I2cOutputQueueReader& i2cOutputQueueReader,
    M40::Spi::SpiOutputQueueReader& spiOutputQueueReader,
    M60::I2c::I2cTaskDeviceDriversDelegate& i2cTaskDeviceDriversDelegate,
    M60::Spi::SpiTaskDeviceDriversDelegate& spiTaskDeviceDriversDelegate,
    M80::Random::IRandom& random,
    M90::Assert::IAssert& assert,
    M90::Container::IContainerUtilities& containerUtilities,
    M90::Log::ILog& log,
    M90::Math::IMathUtilities& mathUtilities,
    M90::String::IStringUtilities& stringUtilities,
    M90::Time::ITimeUtilities& timeUtilities)
{
    TasksBuilder tasksBuilder(GetContext());

    tasksBuilder.BuildTasksContext(
        i2cOutputQueueReader,
        spiOutputQueueReader,
        i2cTaskDeviceDriversDelegate,
        spiTaskDeviceDriversDelegate,
        random,
        assert,
        containerUtilities,
        log,
        mathUtilities,
        stringUtilities,
        timeUtilities);
}
