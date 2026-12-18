#pragma once

#include "../Context/Context.hpp"
#include <memory>

namespace M00
{
class WatchDog;
class DiagnosticsManager;
}
namespace M00::Queues { class DiagnosticsQueueReader; }
using M00::WatchDog;
using M00::DiagnosticsManager;
using M00::Queues::DiagnosticsQueueReader;
namespace M30::Diagnostics { class DiagnosticsQueue; }
namespace M30::I2c { class I2cInputQueue; }
namespace M30::I2c { class I2cOutputQueue; }
class I2sInputQueue;
class I2sOutputQueue;
namespace M30::SevenSegmentsDIsplays { class SevenSegmentsDisplaysQueue; }
namespace M30::Spi { class SpiInputQueue; }
namespace M30::Spi { class SpiOutputQueue; }

namespace M30::DateTime
{
    class DateTimeInputQueue;
    class DateTimeOutputQueue;
}

namespace M40::I2c
{
    class I2cOutputQueueReader;
    class I2cInputQueueWriter;
    class IoPinsDomainModel;
    class Lcd2004DomainModel;
    class DateTimeDomainModel;
}

namespace M40::I2s
{
    class I2sOutputQueueReader;
    class I2sInputQueueWriter;
    class SevenSegmentsDisplaysQueueReader;
}

namespace M40::SpiService
{
    class SpiInputQueueWriter;
    class SpiOutputQeuueReader;
    class MicroSdCardDomainModel;
}

namespace M50::I2c
{
    class IMcp23017DeviceModel;
    class ILcd2004DeviceModel;
}

namespace M60::I2c
{
    class I2cTaskDeviceDriversDelegate;
}

namespace M60::I2s
{
    class I2sTaskDeviceDriversDelegate;
}


namespace M60::SevenSegmentsDisplays
{
    class ITm1637DeviceDriver;
    class SevenSegmentsDisplaysTaskDeviceDriversDelegate;
}

namespace M80::RandomService
{
    class IRandomService;
}

namespace M80::UartService
{
    class IUartService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::Container
{
    class IContainerUtilities;
}

namespace M90::Log
{
    class Ilog;
}

namespace M90::Math
{
    class IMathUtilities;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M90::Time
{
    class ITimeUtilities;
}

class Builder
{
public:
    explicit Builder();

    Builder(
        const Builder&) = delete;
    
    Builder& operator=(
        const Builder&) = delete;
    
    Builder(
        Builder&&) = delete;
    
    Builder& operator=(
        Builder&&) = delete;

    virtual ~Builder() = default;

    Context& GetContext();
    
    void Build();

protected:
    virtual void BuildUtilitiesContext();

    virtual void BuildServicesContext() = 0;

    virtual void BuildDeviceDriversContext(
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities);
        
    virtual void BuildDeviceModelsContext(
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::String::IStringUtilities& stringUtilities);

    virtual void BuildDomainModelsContext(
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log);
    
    virtual void BuildDomainModelsQueueProcessorsContext(
        M30::Diagnostics::DiagnosticsQueue& diagnosticsQueue,
        WatchDog& watchDog,
        DiagnosticsManager& diagnosticsManager,
        M30::I2c::I2cInputQueue& i2cInputQueue,
        M30::I2c::I2cOutputQueue& i2cOutputQueue,
        I2sInputQueue& i2sInputQueue,
        I2sOutputQueue& i2sOutputQueue,
        M30::SevenSegmentsDIsplays::SevenSegmentsDisplaysQueue& sevenSegmentsDisplaysQueue,
        M30::Spi::SpiInputQueue& spiInputQueue,
        M30::Spi::SpiOutputQueue& spiOutputQueue,
        M40::I2c::Lcd2004DomainModel& lcd2004,
        M40::I2c::IoPinsDomainModel& ioPins,
        M40::I2s::I2sDac& i2sDac,
        M40::I2s::I2sMicrophone& i2sMicrophone,
        M40::I2s::I2sMixer& i2sMixer,
        M40::SevenSegmentsDisplays::Tm1637DomainModel& tm1637CentralPanel,
        M40::SevenSegmentsDisplays::Tm1637DomainModel& tm1637Player1,
        M40::SevenSegmentsDisplays::Tm1637DomainModel& tm1637Player2,
        M40::SpiService::MicroSdCardDomainModel& microSdCard,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities);

    virtual void BuildTaskDeviceDriversDelegates(
        M40::I2c::I2cInputQueueWriter& i2cInputQueueWriter,
        M40::I2c::IoPinsDomainModel& ioPins,
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
        M60::I2c::ILcd2004DeviceDriver& lcd2004DeviceDriver,
        M60::I2c::IMcp23017DeviceDriver& mcp23017DeviceDriver,
        M60::SevenSegmentsDisplays::ITm1637DeviceDriver& tm1637CentralPanel,
        M60::SevenSegmentsDisplays::ITm1637DeviceDriver& tm1637Player1,
        M60::SevenSegmentsDisplays::ITm1637DeviceDriver& tm1637Player2,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::Time::ITimeUtilities& timeUtilities);

    virtual void BuildQueuesContext(
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities);

    
    virtual void BuildTasksContext(
        WatchDog& watchDog,
        DiagnosticsQueueReader& diagnosticsQueueReader,
        M40::I2c::I2cOutputQueueReader& i2cOutputQueueReader,
        M40::I2s::I2sOutputQueueReader& i2sOutputQueueReader,
        M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader& sevenSegmentsQueueReader,
        M40::SpiService::SpiOutputQueueReader& spiOutputQueueReader,
        M60::I2c::I2cTaskDeviceDriversDelegate& i2cTaskDeviceDriversDelegate,
        M60::I2s::I2sTaskDeviceDriversDelegate& i2sTaskDeviceDriversDelegate,
        M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate& 
            sevenSegmentsDisplaysTaskDeviceDriversDelegate,
        M60::SpiService::SpiTaskDeviceDriversDelegate& spiTaskDeviceDriversDelegate,
        M80::RandomService::IRandomService& randomService,
        M80::UartService::IUartService& uartService,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::Log::ILog& log,
        M90::Math::IMathUtilities& mathUtilities,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities);

    virtual void BuildSystemContext(
        M80::UartService::IUartService& uartService,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities);

private:
    std::unique_ptr<Context> _context;
};