#include "../../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../M50_DeviceModels/I2s/I2sDeviceModel.hpp"
#include "../../M50_DeviceModels/I2s/Inmp1441/Inmp1441DeviceModel.hpp"
#include "../../M50_DeviceModels/I2s/Max53987a/Max53987aDeviceModel.hpp"
#include "DeviceModelsContext.hpp"

DeviceModelsContext::DeviceModelsContext()
:
    _microSdCardDeviceModel(nullptr),
    _i2sDeviceModel(nullptr),
    _inmp1441DeviceModel(nullptr),
    _max53987aDeviceModel(nullptr)
{
    // No functionality required
}

DeviceModelsContext::~DeviceModelsContext() // NOSONAR: No =default
{
    // No actions needed. Do not make = default.
}

void DeviceModelsContext::Set( // NOSONAR S107: >= 7 parameters
    std::unique_ptr<M50::SpiService::MicroSdCardDeviceModel> microSdCardDeviceModel,
    std::unique_ptr<M50::I2s::I2sDeviceModel> i2sDeviceModel,
    std::unique_ptr<M50::I2s::Inmp1441DeviceModel> inmp1441DeviceModel,
    std::unique_ptr<M50::I2s::Max53987aDeviceModel> max53987aDeviceModel)
{
    _microSdCardDeviceModel = std::move(microSdCardDeviceModel);
    _i2sDeviceModel = std::move(i2sDeviceModel);
    _inmp1441DeviceModel = std::move(inmp1441DeviceModel);
    _max53987aDeviceModel = std::move(max53987aDeviceModel);
}

M50::SpiService::IMicroSdCardDeviceModel& DeviceModelsContext::GetSpecificTypedMicroSdCardDeviceModel()
{
    return *_microSdCardDeviceModel; 
}

M50::IDeviceModel& DeviceModelsContext::GetMicroSdCardDeviceModel()
{
    return *_microSdCardDeviceModel;
}

M50::I2s::II2sDeviceModel& DeviceModelsContext::GetSpecificTypedI2sDeviceModel()
{
    return *_i2sDeviceModel;
}

M50::IDeviceModel& DeviceModelsContext::GetI2sDeviceModel()
{
    return *_i2sDeviceModel;
}

M50::I2s::IInmp1441DeviceModel& DeviceModelsContext::GetSpecificTypedInmp1441DeviceModel()
{
    return *_inmp1441DeviceModel;
}

M50::IDeviceModel& DeviceModelsContext::GetInmp1441DeviceModel()
{
    return *_inmp1441DeviceModel;
}

M50::I2s::IMax53987aDeviceModel& DeviceModelsContext::GetSpecificTypedMax53987aDeviceModel()
{
    return *_max53987aDeviceModel;
}

M50::IDeviceModel& DeviceModelsContext::GetMax53987aDeviceModel()
{
    return *_max53987aDeviceModel;
}
