#include "../../M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.hpp"
#include "DeviceModelsContext.hpp"

DeviceModelsContext::DeviceModelsContext()
:
    _lcd2004DeviceModel(nullptr),
    _mcp23017DeviceModel(nullptr),
    _tm1637DeviceModelCentralPanel(nullptr),
    _tm1637DeviceModelPlayer1(nullptr),
    _tm1637DeviceModelPlayer2(nullptr),
    _microSdCardDeviceModel(nullptr),
    _ds3231DeviceModel(nullptr)
{
    // No functionality required
}

DeviceModelsContext::~DeviceModelsContext() // NOSONAR: No =default
{
    // No actions needed. Do not make = default.
}

void DeviceModelsContext::Set( // NOSONAR S107: >= 7 parameters
    std::unique_ptr<M50::I2c::Lcd2004DeviceModel> lcd2004DeviceModel,
    std::unique_ptr<M50::I2c::Mcp23017DeviceModel> mcp23017DeviceModel,
    std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> tm1637DeviceModelCentralPanel,
    std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> tm1637DeviceModelPlayer1,
    std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel> tm1637DeviceModelPlayer2,
    std::unique_ptr<M50::Spi::MicroSdCardDeviceModel> microSdCardDeviceModel,
    std::unique_ptr<M50::I2c::Ds3231DeviceModel> ds3231DeviceModel)
{
    _lcd2004DeviceModel = std::move(lcd2004DeviceModel);
    _mcp23017DeviceModel = std::move(mcp23017DeviceModel);
    _tm1637DeviceModelCentralPanel = std::move(tm1637DeviceModelCentralPanel);
    _tm1637DeviceModelPlayer1 = std::move(tm1637DeviceModelPlayer1);
    _tm1637DeviceModelPlayer2 = std::move(tm1637DeviceModelPlayer2);
    _microSdCardDeviceModel = std::move(microSdCardDeviceModel);
    _ds3231DeviceModel = std::move(ds3231DeviceModel);
}

M50::I2c::ILcd2004DeviceModel& DeviceModelsContext::GetSpecificTypedLcd2004DeviceModel()
{
    return *_lcd2004DeviceModel;
}

M50::IDeviceModel& DeviceModelsContext::GetLcd2004DeviceModel()
{
    return *_lcd2004DeviceModel; 
}

M50::I2c::IMcp23017DeviceModel& DeviceModelsContext::GetSpecificTypedMcp23017DeviceModel()
{
    return *_mcp23017DeviceModel;
}

M50::IDeviceModel& DeviceModelsContext::GetMcp23017DeviceModel()
{
    return *_mcp23017DeviceModel; 
}

M50::SevenSegmentsDisplays::ITm1637DeviceModel&
    DeviceModelsContext::GetSpecificTypedTm1637DeviceModelCentralPanel()
{
    return *_tm1637DeviceModelCentralPanel;
}

M50::IDeviceModel& DeviceModelsContext::GetTm1637DeviceModelCentralPanel()
{
    return *_tm1637DeviceModelCentralPanel; 
}

M50::SevenSegmentsDisplays::ITm1637DeviceModel&  
    DeviceModelsContext::GetSpecificTypedTm1637DeviceModelPlayer1()
{
    return *_tm1637DeviceModelPlayer1;
}

M50::IDeviceModel&
DeviceModelsContext::GetTm1637DeviceModelPlayer1()
{
    return *_tm1637DeviceModelPlayer1;
}

M50::SevenSegmentsDisplays::ITm1637DeviceModel&  
    DeviceModelsContext::GetSpecificTypedTm1637DeviceModelPlayer2()
{
    return *_tm1637DeviceModelPlayer2; 
}

M50::IDeviceModel&
DeviceModelsContext::GetTm1637DeviceModelPlayer2()
{
    return *_tm1637DeviceModelPlayer2;
}

M50::Spi::IMicroSdCardDeviceModel& DeviceModelsContext::GetSpecificTypedMicroSdCardDeviceModel()
{
    return *_microSdCardDeviceModel; 
}

M50::IDeviceModel& DeviceModelsContext::GetMicroSdCardDeviceModel()
{
    return *_microSdCardDeviceModel;
}

M50::I2c::IDs3231DeviceModel& DeviceModelsContext::GetSpecificTypedDs3231DeviceModel()
{
    return *_ds3231DeviceModel;
}

M50::IDeviceModel& DeviceModelsContext::GetDs3231DeviceModel()
{
    return *_ds3231DeviceModel;
}
