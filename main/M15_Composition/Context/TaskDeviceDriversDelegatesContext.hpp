#pragma once

#include <memory>

namespace M60::I2s
{
    class I2sTaskDeviceDriversDelegate;
}

namespace M60::SpiService
{
    class SpiTaskDeviceDriversDelegate;
}

class TaskDeviceDriversDelegatesContext
{
public:
    /// @brief Do NOT make = default, this causes issues relating to Context class.
    TaskDeviceDriversDelegatesContext();

    TaskDeviceDriversDelegatesContext(
        const TaskDeviceDriversDelegatesContext&) = delete;

    TaskDeviceDriversDelegatesContext& operator=(
        const TaskDeviceDriversDelegatesContext&) = delete;

    TaskDeviceDriversDelegatesContext(
        TaskDeviceDriversDelegatesContext&&) = delete;

    TaskDeviceDriversDelegatesContext& operator=(
        TaskDeviceDriversDelegatesContext&&) = delete;

    /// @brief Do NOT make = default, this causes issues relating to Context class.
    ~TaskDeviceDriversDelegatesContext();

    void Set(
        std::unique_ptr<M60::I2s::I2sTaskDeviceDriversDelegate> i2sTaskDeviceDriversDelegate,
        std::unique_ptr<M60::SpiService::SpiTaskDeviceDriversDelegate> spiTaskDeviceDriversDelegate);

    M60::I2s::I2sTaskDeviceDriversDelegate& GetI2sTaskDeviceDriversDelegate();

    M60::SpiService::SpiTaskDeviceDriversDelegate& GetSpiTaskDeviceDriversDelegate();

private:
    std::unique_ptr<M60::I2s::I2sTaskDeviceDriversDelegate> _i2sTaskDeviceDriversDelegate;

    std::unique_ptr<M60::SpiService::SpiTaskDeviceDriversDelegate> _spiTaskDeviceDriversDelegate;
};
