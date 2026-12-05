#pragma once

#include <memory>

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
    class SevenSegmentsDisplaysTaskDeviceDriversDelegate;
}

namespace M60::Spi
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
        std::unique_ptr<M60::I2c::I2cTaskDeviceDriversDelegate> i2cTaskDeviceDriversDelegate,
        std::unique_ptr<M60::I2s::I2sTaskDeviceDriversDelegate> i2sTaskDeviceDriversDelegate,
        std::unique_ptr<M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate> 
            sevenSegmentsDisplaysTaskDeviceDriversDelegate,
        std::unique_ptr<M60::Spi::SpiTaskDeviceDriversDelegate> spiTaskDeviceDriversDelegate);

    M60::I2c::I2cTaskDeviceDriversDelegate& GetI2cTaskDeviceDriversDelegate();

    M60::I2s::I2sTaskDeviceDriversDelegate& GetI2sTaskDeviceDriversDelegate();

    M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate& 
        GetSevenSegmentsDisplaysTaskDeviceDriversDelegate();

    M60::Spi::SpiTaskDeviceDriversDelegate& GetSpiTaskDeviceDriversDelegate();

private:
    std::unique_ptr<M60::I2c::I2cTaskDeviceDriversDelegate> _i2cTaskDeviceDriversDelegate;

    std::unique_ptr<M60::I2s::I2sTaskDeviceDriversDelegate> _i2sTaskDeviceDriversDelegate;

    std::unique_ptr<M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate> 
        _sevenSegmentsDisplaysTaskDeviceDriversDelegate;

    std::unique_ptr<M60::Spi::SpiTaskDeviceDriversDelegate> _spiTaskDeviceDriversDelegate;
};
