#pragma once

#include <memory>

#include "../../M30_Messages/Types.hpp"
#include "../../M60_DeviceDrivers/Spi/SpiDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/Ws28xx/Ws2812Rmt.hpp"
#include "../../M60_DeviceDrivers/Ws28xx/Ws28xxDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/Spi/MicroSdCard/MicroSdCardDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2s/I2sDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2s/Inmp1441/Inmp1441DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2s/Max53987a/Max53987aDeviceDriver.hpp"


namespace M60::I2s
{
    class PAssiveBuzzerDeviceDriver;
}

namespace M60
{
    class IDeviceDriver;

    namespace Spi
    {
        class ISpiDeviceDriver;
    }

    namespace Ws28xx
    {
        class IWs2812Rmt;
    }
}

namespace M90::Assert
{
    class IAssert;
}

class DeviceDriversContext
{
public:
    explicit DeviceDriversContext(
        M90::Assert::IAssert& assert);

    DeviceDriversContext(
        const DeviceDriversContext&) = delete;

    DeviceDriversContext& operator=(
        const DeviceDriversContext&) = delete;

    DeviceDriversContext(
        DeviceDriversContext&&) = delete;

    DeviceDriversContext& operator=(
        DeviceDriversContext&&) = delete;

    ~DeviceDriversContext() = default;

    void SetSpiDeviceDriver(
        std::unique_ptr<M60::SpiService::SpiDeviceDriver> spiDeviceDriver);

    void SetWs2812Rmt(
        std::unique_ptr<M60::Ws28xx::IWs2812Rmt> ws2812Rmt);

    void SetWs28xxDeviceDriver(
        std::unique_ptr<M60::Ws28xx::Ws28xxDeviceDriver> ws28xxDeviceDriver);

    void SetMicroSdCardDeviceDriver(
        std::unique_ptr<M60::SpiService::MicroSdCardDeviceDriver> microSdCardDeviceDriver);

    void SetI2sDeviceDriver(
        std::unique_ptr<M60::I2s::I2sDeviceDriver> i2sDeviceDriver);
    
    void SetInmp1441DeviceDriver(
        std::unique_ptr<M60::I2s::Inmp1441DeviceDriver> inmp1441DeviceDriver);

    void SetMax53987aDeviceDriver(
        std::unique_ptr<M60::I2s::Max53987aDeviceDriver> max53987aDeviceDriver);

    M60::SpiService::ISpiDeviceDriver& GetSpiTypedSpiDeviceDriver();

    M60::Ws28xx::IWs2812Rmt& GetWs2812Rmt();

    M60::Ws28xx::IWs28xxDeviceDriver& GetSpecificTypedWs28xxDeviceDriver();

    M60::IDeviceDriver& GetWs28xxDeviceDriver();
    
    M60::SpiService::IMicroSdCardDeviceDriver& GetSpecificTypedMicroSdCardDeviceDriver();
    
    M60::IDeviceDriver& GetMicroSdCardDeviceDriver();

    M60::I2s::I2sDeviceDriver& GetSpecificTypedI2sDeviceDriver();

    M60::I2s::II2sDeviceDriver& GetI2sTypedI2sDeviceDriver();

    M60::I2s::IInmp1441DeviceDriver& GetSpecificTypedInmp1441DeviceDriver();

    M60::I2s::II2sDeviceDriver& GetI2sTypedInmp1441DeviceDriver();

    M60::IDeviceDriver& GetInmp1441DeviceDriver();
    
    M60::I2s::IMax53987aDeviceDriver& GetSpecificTypedMax53987aDeviceDriver();

    M60::I2s::II2sDeviceDriver& GetI2sTypedMax53987aDeviceDriver();

    M60::IDeviceDriver& GetMax53987aDeviceDriver();
    
private:
    std::unique_ptr<M60::SpiService::SpiDeviceDriver> _spiDeviceDriver;

    std::unique_ptr<M60::Ws28xx::Ws2812Rmt> _ws2812Rmt;

    std::unique_ptr<M60::Ws28xx::Ws28xxDeviceDriver> _ws28xxDeviceDriver;

    std::unique_ptr<M60::SpiService::MicroSdCardDeviceDriver> _microSdCardDeviceDriver;

    std::unique_ptr<M60::I2s::I2sDeviceDriver> _i2sDeviceDriver;

    std::unique_ptr<M60::I2s::Inmp1441DeviceDriver> _inmp1441DeviceDriver;

    std::unique_ptr<M60::I2s::Max53987aDeviceDriver> _max53987aDeviceDriver;

    M90::Assert::IAssert &_assert;
};
