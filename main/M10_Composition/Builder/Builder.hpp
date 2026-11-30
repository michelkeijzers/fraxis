#pragma once

#include "../Context/Context.hpp"
#include <memory>

class WatchDog;
class DiagnosticsManager;
class DiagnosticsQueue;
class I2cInputQueue;
class I2cOutputQueue;
class I2sInputQueue;
class I2sOutputQueue;
class SevenSegmentsDisplaysQueue;
class DateTimeInputQueue;
class DateTimeOutputQueue;
class SpiInputQueue;
class SpiOutputQueue;
class PassiveBuzzerQueue;

namespace M40::I2c
{
    class I2cOutputQueueReader;
    class I2cInputQueueWriter;
    class IoPins;
    class Lcd2004;
}

namespace M40::I2s
{
    class I2sOutputQueueReader;
    class I2sInputQueueWriter;
    class SevenSegmentsDisplaysQueueReader;
}
    class DateTimeModel;
    class DateTimeOutputQueueReader;
    class DateTimeInputQueueWriter;

namespace M40::Spi
{
    class SpiInputQueueWriter;
    class SpiOutputQeuueReader;
    class MicroSdCard;
}

namespace M50::I2c
{
    class IMcp23017DeviceModel;
    class ILcd2004DeviceModel;
    class IWs28xxDeviceModel;
}

namespace M60::I2c
{
    class I2cTaskDeviceDriversDelegate;
}

namespace M60::I2s
{
    class I2sTaskDeviceDriversDelegate;
}

namespace M60::PassiveBuzzer
{
    class PassiveBuzzerTaskDeviceDriversDelegate;
}

namespace M60::SevenSegmentsDisplays
{
    class ITm1637DeviceDriver;
    class SevenSegmentsDisplaysTaskDeviceDriversDelegate;
}

namespace M60::Ws28xx
{
    class Ws28xxDeviceDriver;
}

namespace M80::Random
{
    class IRandom;
}

namespace M80::Uart
{
    class IUart;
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
        M90::Log::ILog& log,
        M90::Algorithm::IAlgorithm& algorithm);
    
    virtual void BuildDomainModelsQueueProcessorsContext(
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
        M40::SevenSegmentsDisplays::Tm1637& tm1637Player1,
        M40::SevenSegmentsDisplays::Tm1637& tm1637Player2,
        PassiveBuzzerQueue& passiveBuzzerQueue,
        M40::PassiveBuzzer::PassiveBuzzer& passiveBuzzer,
        M40::Spi::MicroSdCard& microSdCard,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities);
        M40::I2c::DateTimeModel& dateTimeModel,

    virtual void BuildTaskDeviceDriversDelegates(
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
        M90::Time::ITimeUtilities& timeUtilities);

    virtual void BuildQueuesContext(
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities);

    virtual void BuildDateTimeDomainModelsQueueProcessorsContext(
        DateTimeInputQueue& dateTimeInputQueue,
        DateTimeOutputQueue& dateTimeOutputQueue,
        M40::I2c::DateTimeModel& dateTimeModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities);
    
    virtual void BuildTasksContext(
        WatchDog& watchDog,
        DiagnosticsQueueReader& diagnosticsQueueReader,
        M40::I2c::I2cOutputQueueReader& i2cOutputQueueReader,
        M40::I2s::I2sOutputQueueReader& i2sOutputQueueReader,
        M40::LedStrips::LedStripsQueueReader& ledStripsQueueReader,
        M40::SevenSegmentsDisplays::SevenSegmentsDisplaysQueueReader& sevenSegmentsQueueReader,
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
        M90::Time::ITimeUtilities& timeUtilities);

    virtual void BuildSystemContext(
        M80::Uart::IUart& uart,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities);

private:
    std::unique_ptr<Context> _context;
};