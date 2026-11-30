#include "../../M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.hpp"
#include "../../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../M50_DeviceModels/I2s/I2sDeviceModel.hpp"
#include "../../M50_DeviceModels/I2s/Inmp1441/Inmp1441DeviceModel.hpp"
#include "../../M50_DeviceModels/I2s/Max53987a/Max53987aDeviceModel.hpp"
#include "../../M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/DateTime/DateTimeDeviceModel.hpp"
#include "DeviceModelsContext.hpp"

DeviceModelsContext::DeviceModelsContext()
:
    _lcd2004DeviceModel(nullptr),
    _mcp23017DeviceModel(nullptr),
    _tm1637DeviceModelCentralPanel(nullptr),
    _tm1637DeviceModelPlayer1(nullptr),
    _tm1637DeviceModelPlayer2(nullptr),
    _ws28xxDeviceModel(nullptr),
    _microSdCardDeviceModel(nullptr),
    _i2sDeviceModel(nullptr),
    _inmp1441DeviceModel(nullptr),
    _max53987aDeviceModel(nullptr),
    _passiveBuzzerDeviceModel(nullptr),
    _dateTimeDeviceModel(nullptr)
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
    std::unique_ptr<M50::Ws28xx::Ws28xxDeviceModel> ws28xxDeviceModel,
    std::unique_ptr<M50::Spi::MicroSdCardDeviceModel> microSdCardDeviceModel,
    std::unique_ptr<M50::I2s::I2sDeviceModel> i2sDeviceModel,
    std::unique_ptr<M50::I2s::Inmp1441DeviceModel> inmp1441DeviceModel,
    std::unique_ptr<M50::I2s::Max53987aDeviceModel> max53987aDeviceModel,
    std::unique_ptr<M50::PassiveBuzzer::PassiveBuzzerDeviceModel> passiveBuzzerDeviceModel,
    std::unique_ptr<M50::I2c::DateTimeDeviceModel> dateTimeDeviceModel)
{
    _lcd2004DeviceModel = std::move(lcd2004DeviceModel);
    _mcp23017DeviceModel = std::move(mcp23017DeviceModel);
    _tm1637DeviceModelCentralPanel = std::move(tm1637DeviceModelCentralPanel);
    _tm1637DeviceModelPlayer1 = std::move(tm1637DeviceModelPlayer1);
    _tm1637DeviceModelPlayer2 = std::move(tm1637DeviceModelPlayer2);
    _ws28xxDeviceModel = std::move(ws28xxDeviceModel);
    _microSdCardDeviceModel = std::move(microSdCardDeviceModel);
    _i2sDeviceModel = std::move(i2sDeviceModel);
    _inmp1441DeviceModel = std::move(inmp1441DeviceModel);
    _max53987aDeviceModel = std::move(max53987aDeviceModel);
    _passiveBuzzerDeviceModel = std::move(passiveBuzzerDeviceModel);
    _dateTimeDeviceModel = std::move(dateTimeDeviceModel);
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

M50::Ws28xx::IWs28xxDeviceModel& DeviceModelsContext::GetSpecificTypedWs28xxDeviceModel()
{
    return *_ws28xxDeviceModel;
}

M50::IDeviceModel& DeviceModelsContext::GetWs28xxDeviceModel()
{
    return *_ws28xxDeviceModel; 
}

M50::Spi::IMicroSdCardDeviceModel& DeviceModelsContext::GetSpecificTypedMicroSdCardDeviceModel()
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

M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& 
    DeviceModelsContext::GetSpecificTypedPassiveBuzzerDeviceModel()
{
    return *_passiveBuzzerDeviceModel;
}

M50::IDeviceModel& DeviceModelsContext::GetPassiveBuzzerDeviceModel()
{
    return *_passiveBuzzerDeviceModel;
}

M50::I2c::IDateTimeDeviceModel& DeviceModelsContext::GetSpecificTypedDateTimeDeviceModel()
{
    return *_dateTimeDeviceModel;
}

M50::IDeviceModel& DeviceModelsContext::GetDateTimeDeviceModel()
{
    return *_dateTimeDeviceModel;
}
