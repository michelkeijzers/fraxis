#include "TaskDeviceDriversDelegatesContext.hpp"
#include "../../M60_DeviceDrivers/I2c/I2cTaskDeviceDriversDelegate.hpp"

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
    
    std::unique_ptr<M60::I2c::I2cTaskDeviceDriversDelegate> i2cTaskDeviceDriversDelegate)
{
    _i2cTaskDeviceDriversDelegate = std::move(i2cTaskDeviceDriversDelegate);
}

M60::I2c::I2cTaskDeviceDriversDelegate&
TaskDeviceDriversDelegatesContext::GetI2cTaskDeviceDriversDelegate()
{
    return *_i2cTaskDeviceDriversDelegate;
}
