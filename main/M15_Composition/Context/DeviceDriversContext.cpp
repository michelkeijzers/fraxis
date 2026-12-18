#include "DeviceDriversContext.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include <memory>


DeviceDriversContext::DeviceDriversContext(
    M90::Assert::IAssert& assert)
:
    _spiDeviceDriver(nullptr),
    _ws2812Rmt(nullptr),
    _ws28xxDeviceDriver(nullptr),
    _microSdCardDeviceDriver(nullptr),
    _i2sDeviceDriver(nullptr),
    _inmp1441DeviceDriver(nullptr),
    _max53987aDeviceDriver(nullptr),
    _assert(assert)
{
    // No actions required.
}

void DeviceDriversContext::SetSpiDeviceDriver(
    std::unique_ptr<M60::SpiService::SpiDeviceDriver> spiDeviceDriver)
{
    auto* realDriver = static_cast<M60::SpiService::SpiDeviceDriver*>(spiDeviceDriver.release());
    _spiDeviceDriver = std::unique_ptr<M60::SpiService::SpiDeviceDriver>(realDriver);
}

void DeviceDriversContext::SetWs2812Rmt(
    std::unique_ptr<M60::Ws28xx::IWs2812Rmt> ws2812Rmt)
{
    auto* realWs2812Rmt = static_cast<M60::Ws28xx::Ws2812Rmt*>(ws2812Rmt.release());
    _ws2812Rmt = std::unique_ptr<M60::Ws28xx::Ws2812Rmt>(realWs2812Rmt);
}

void DeviceDriversContext::SetWs28xxDeviceDriver(
    std::unique_ptr<M60::Ws28xx::Ws28xxDeviceDriver> ws28xxDeviceDriver)
{
    auto* realDriver = static_cast<M60::Ws28xx::Ws28xxDeviceDriver*>(ws28xxDeviceDriver.release());
    _ws28xxDeviceDriver = std::unique_ptr<M60::Ws28xx::Ws28xxDeviceDriver>(realDriver);
}

void DeviceDriversContext::SetMicroSdCardDeviceDriver(
    std::unique_ptr<M60::SpiService::MicroSdCardDeviceDriver> microSdCardDeviceDriver)
{
    _microSdCardDeviceDriver = std::move(microSdCardDeviceDriver);
}

void DeviceDriversContext::SetI2sDeviceDriver(
    std::unique_ptr<M60::I2s::I2sDeviceDriver> i2sDeviceDriver)
{
    _i2sDeviceDriver = std::move(i2sDeviceDriver);
}

void DeviceDriversContext::SetInmp1441DeviceDriver(
    std::unique_ptr<M60::I2s::Inmp1441DeviceDriver> inmp1441DeviceDriver)
{
    _inmp1441DeviceDriver = std::move(inmp1441DeviceDriver);
}

void DeviceDriversContext::SetMax53987aDeviceDriver(
    std::unique_ptr<M60::I2s::Max53987aDeviceDriver> max53987aDeviceDriver)
{
    _max53987aDeviceDriver = std::move(max53987aDeviceDriver);
}

M60::SpiService::ISpiDeviceDriver& DeviceDriversContext::GetSpiTypedSpiDeviceDriver()
{
    return *_spiDeviceDriver;
}

M60::Ws28xx::IWs2812Rmt& DeviceDriversContext::GetWs2812Rmt()
{
    return *_ws2812Rmt;
}

M60::Ws28xx::IWs28xxDeviceDriver& DeviceDriversContext::GetSpecificTypedWs28xxDeviceDriver()
{
    return *_ws28xxDeviceDriver;
}

M60::IDeviceDriver& DeviceDriversContext::GetWs28xxDeviceDriver()
{
    return *_ws28xxDeviceDriver;
}

M60::SpiService::IMicroSdCardDeviceDriver& DeviceDriversContext::GetSpecificTypedMicroSdCardDeviceDriver()
{
    return *_microSdCardDeviceDriver;
}

M60::IDeviceDriver& DeviceDriversContext::GetMicroSdCardDeviceDriver()
{
    return *_microSdCardDeviceDriver;
}

M60::I2s::I2sDeviceDriver& DeviceDriversContext::GetSpecificTypedI2sDeviceDriver()
{
    return *_i2sDeviceDriver;
}

M60::I2s::II2sDeviceDriver& DeviceDriversContext::GetI2sTypedI2sDeviceDriver()
{
    return *_i2sDeviceDriver;
}

M60::I2s::IInmp1441DeviceDriver& DeviceDriversContext::GetSpecificTypedInmp1441DeviceDriver()
{
    return *_inmp1441DeviceDriver;
}

M60::I2s::II2sDeviceDriver& DeviceDriversContext::GetI2sTypedInmp1441DeviceDriver()
{
    return *_inmp1441DeviceDriver;
}

M60::I2s::IMax53987aDeviceDriver& DeviceDriversContext::GetSpecificTypedMax53987aDeviceDriver()
{
    return *_max53987aDeviceDriver;
}

M60::I2s::II2sDeviceDriver& DeviceDriversContext::GetI2sTypedMax53987aDeviceDriver()
{
    return *_max53987aDeviceDriver;
}

M60::PassiveBuzzer::IPassiveBuzzerDeviceDriver& 
    DeviceDriversContext::GetSpecificTypedPassiveBuzzerDeviceDriver()
{
    return *_passiveBuzzerDeviceDriver;
}

M60::IDeviceDriver& DeviceDriversContext::GetPassiveBuzzerDeviceDriver()
{
    return *_passiveBuzzerDeviceDriver;
}
