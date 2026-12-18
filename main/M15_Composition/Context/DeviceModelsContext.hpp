#pragma once

#include <memory>

// Forward declarations of device models

namespace M50
{
    class IDeviceModel;
}

namespace M50::SpiService
{
    class IMicroSdCardDeviceModel;
    class MicroSdCardDeviceModel;
}

namespace M50::I2s
{
    class II2sDeviceModel;
    class I2sDeviceModel;
    class IInmp1441DeviceModel;
    class Inmp1441DeviceModel;
    class IMax53987aDeviceModel;
    class Max53987aDeviceModel;
}

class DeviceModelsContext
{
public:
    // Do not make = default.
    DeviceModelsContext();

    DeviceModelsContext(
        const DeviceModelsContext&) = delete;

    DeviceModelsContext& operator=(
        const DeviceModelsContext&) = delete;

    DeviceModelsContext(
        DeviceModelsContext&&) = delete;

    DeviceModelsContext& operator=(
        DeviceModelsContext&&) = delete;

    // Do not make = default.
    ~DeviceModelsContext();

    void Set(
        std::unique_ptr<M50::SpiService::MicroSdCardDeviceModel> microSdCardDeviceModel,
        std::unique_ptr<M50::I2s::I2sDeviceModel> i2sDeviceModel,
        std::unique_ptr<M50::I2s::Inmp1441DeviceModel> inmp1441DeviceModel,
        std::unique_ptr<M50::I2s::Max53987aDeviceModel> max53987aDeviceModel);

    M50::SpiService::IMicroSdCardDeviceModel &GetSpecificTypedMicroSdCardDeviceModel();

    M50::IDeviceModel& GetMicroSdCardDeviceModel();

    M50::I2s::II2sDeviceModel& GetSpecificTypedI2sDeviceModel();

    M50::IDeviceModel& GetI2sDeviceModel();

    M50::I2s::IInmp1441DeviceModel& GetSpecificTypedInmp1441DeviceModel();

    M50::IDeviceModel& GetInmp1441DeviceModel();

    M50::I2s::IMax53987aDeviceModel& GetSpecificTypedMax53987aDeviceModel();

    M50::IDeviceModel& GetMax53987aDeviceModel();
    
private:
    std::unique_ptr<M50::SpiService::MicroSdCardDeviceModel> _microSdCardDeviceModel;

    std::unique_ptr<M50::I2s::I2sDeviceModel> _i2sDeviceModel;

    std::unique_ptr<M50::I2s::Inmp1441DeviceModel> _inmp1441DeviceModel;

    std::unique_ptr<M50::I2s::Max53987aDeviceModel> _max53987aDeviceModel;
};
