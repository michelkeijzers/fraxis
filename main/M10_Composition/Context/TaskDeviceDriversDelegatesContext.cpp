#include "TaskDeviceDriversDelegatesContext.hpp"
#include "../../M60_DeviceDrivers/I2c/I2cTaskDeviceDriversDelegate.hpp"
#include "../../M60_DeviceDrivers/SevenSegmentsDisplays/SevenSegmentsDisplaysTaskDeviceDriversDelegate.hpp"
#include "../../M60_DeviceDrivers/Spi/SpiTaskDeviceDriversDelegate.hpp"

// Do not make default.
TaskDeviceDriversDelegatesContext::TaskDeviceDriversDelegatesContext()
{
    // No functionality required.
}

// Do not make default.
TaskDeviceDriversDelegatesContext::~TaskDeviceDriversDelegatesContext() // NOSONAR S3490: no isdefault
{
    // No functionality required.
}

void TaskDeviceDriversDelegatesContext::Set(
    
    std::unique_ptr<M60::I2c::I2cTaskDeviceDriversDelegate> i2cTaskDeviceDriversDelegate,
    std::unique_ptr<M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate> 
        sevenSegmentsDisplaysTaskDeviceDriversDelegate,
    std::unique_ptr<M60::Spi::SpiTaskDeviceDriversDelegate> spiTaskDeviceDriversDelegate)
{
    _i2cTaskDeviceDriversDelegate = std::move(i2cTaskDeviceDriversDelegate);
    _sevenSegmentsDisplaysTaskDeviceDriversDelegate = std::move(
        sevenSegmentsDisplaysTaskDeviceDriversDelegate);
    _spiTaskDeviceDriversDelegate = std::move(spiTaskDeviceDriversDelegate);
}

M60::I2c::I2cTaskDeviceDriversDelegate&
TaskDeviceDriversDelegatesContext::GetI2cTaskDeviceDriversDelegate()
{
    return *_i2cTaskDeviceDriversDelegate;
}

M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate&
TaskDeviceDriversDelegatesContext::GetSevenSegmentsDisplaysTaskDeviceDriversDelegate()
{
    return *_sevenSegmentsDisplaysTaskDeviceDriversDelegate;
}

M60::Spi::SpiTaskDeviceDriversDelegate&
TaskDeviceDriversDelegatesContext::GetSpiTaskDeviceDriversDelegate()
{
    return *_spiTaskDeviceDriversDelegate;
}
