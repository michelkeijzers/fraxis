#include "TaskDeviceDriversDelegatesContext.hpp"
#include "../../M60_DeviceDrivers/I2s/I2sTaskDeviceDriversDelegate.hpp"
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
    
    std::unique_ptr<M60::I2s::I2sTaskDeviceDriversDelegate> i2sTaskDeviceDriversDelegate,
    std::unique_ptr<M60::SpiService::SpiTaskDeviceDriversDelegate> spiTaskDeviceDriversDelegate)
{
    _i2sTaskDeviceDriversDelegate = std::move(i2sTaskDeviceDriversDelegate);
    _spiTaskDeviceDriversDelegate = std::move(spiTaskDeviceDriversDelegate);
}

M60::I2s::I2sTaskDeviceDriversDelegate&
TaskDeviceDriversDelegatesContext::GetI2sTaskDeviceDriversDelegate()
{
    return *_i2sTaskDeviceDriversDelegate;
}

M60::SpiService::SpiTaskDeviceDriversDelegate&
TaskDeviceDriversDelegatesContext::GetSpiTaskDeviceDriversDelegate()
{
    return *_spiTaskDeviceDriversDelegate;
}
