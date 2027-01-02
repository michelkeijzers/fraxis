// @file I2cContext.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2cContext.hpp"
#include "../../M00_System/Tasks/I2cTask.hpp"
#include "../../M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../M40_DomainModels/I2c/DateTime/DateTimeDomainModel.hpp"
#include "../../M40_DomainModels/I2c/IoPins/IoPinsDomainModel.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../../M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/I2cDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/I2cTaskDeviceDriversDelegate.hpp"
#include "../../M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/Mcp23017/Mcp23017DeviceDriver.hpp"
#include "../../M80_Services/I2cService/I2cService.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"

#include <utility>

// Constructors/destructor

namespace M10::I2c
{
    I2cContext::I2cContext()
    :
        _task(nullptr), 
        _inputQueue(nullptr), 
        _rtosInputQueue(nullptr),
        _outputQueue(nullptr), 
        _rtosOutputQueue(nullptr),
        _inputQueueWriter(nullptr),
        _outputQueueReader(nullptr),
        _dateTimeDomainModel(nullptr),
        _lcd2004DomainModel(nullptr),
        _ioPinsDomainModel(nullptr),
        _ds3231DeviceModel(nullptr),
        _lcd2004DeviceModel(nullptr),
        _mcp23017DeviceModel(nullptr),
        _i2cDeviceDriver(nullptr), 
        _ds3231DeviceDriver(nullptr),
        _lcd2004DeviceDriver(nullptr),
        _mcp23017DeviceDriver(nullptr),
        _taskDeviceDriversDelegate(nullptr), 
        _i2cService(nullptr)
    {
        // No functionality required.
    }

    I2cContext::~I2cContext() = default;

    // Initialization

    void I2cContext::Initialize()
    {
        (void)GetI2cDeviceDriver().Initialize();

        GetDs3231BaseDeviceModel().Initialize();
        _ds3231DeviceDriver->Initialize();

        GetLcd2004BaseDeviceModel().Initialize();
        _lcd2004DeviceDriver->Initialize();

        GetMcp23017BaseDeviceModel().Initialize();
        _mcp23017DeviceDriver->Initialize();

        GetTaskDeviceDriversDelegate().Initialize();
    }

    // Task

    I2cTask& I2cContext::GetTask() 
    {
        return *_task; 
    }

    void I2cContext::SetTask(std::unique_ptr<I2cTask> task)
    {
        _task = std::move(task);
    }

    // Queues

    M30::I2c::I2cInputQueue& I2cContext::GetInputQueue()
    {
        return *_inputQueue;
    }

    M30::I2c::I2cOutputQueue& I2cContext::GetOutputQueue()
    {
        return *_outputQueue;
    }

    void I2cContext::SetInputQueue(
        std::unique_ptr<M30::I2c::I2cInputQueue> queue)
    {
        _inputQueue = std::move(queue);
    }

    void I2cContext::SetRtosInputQueue(
        std::unique_ptr<M81::RtosQueue::RtosQueue> queue)
    {
        _rtosInputQueue = std::move(queue);
    }

    void
    I2cContext::SetOutputQueue(
        std::unique_ptr<M30::I2c::I2cOutputQueue> queue)
    {
        _outputQueue = std::move(queue);
    }

    void I2cContext::SetRtosOutputQueue(
        std::unique_ptr<M81::RtosQueue::RtosQueue> queue)
    {
        _rtosOutputQueue = std::move(queue);
    }

    // M30::Queue readers/writers

    M40::I2c::I2cInputQueueWriter& I2cContext::GetInputQueueWriter()
    {
        return *_inputQueueWriter;
    }

    void I2cContext::SetInputQueueWriter(
        std::unique_ptr<M40::I2c::I2cInputQueueWriter> inputQueueWriter)
    {
        _inputQueueWriter = std::move(inputQueueWriter);
    }

    M40::I2c::I2cOutputQueueReader& I2cContext::GetOutputQueueReader()
    {
        return *_outputQueueReader;
    }

    void I2cContext::SetOutputQueueReader(
        std::unique_ptr<M40::I2c::I2cOutputQueueReader> outputQueueReader)
    {
        _outputQueueReader = std::move(outputQueueReader);
    }

    // Domain models

    M40::I2c::DateTimeDomainModel& I2cContext::GetDateTimeDomainModel()
    {
        return *_dateTimeDomainModel;
    }

    void I2cContext::SetDateTimeDomainModel(
        std::unique_ptr<M40::I2c::DateTimeDomainModel> model)
    {
        _dateTimeDomainModel = std::move(model);
    }

    M40::I2c::IoPinsDomainModel& I2cContext::GetIoPinsDomainModel()
    {
        return *_ioPinsDomainModel;
    }

    void I2cContext::SetIoPinsDomainModel(
        std::unique_ptr<M40::I2c::IoPinsDomainModel> model)
    {
        _ioPinsDomainModel = std::move(model);
    }

    M40::I2c::Lcd2004DomainModel& I2cContext::GetLcd2004DomainModel()
    {
        return *_lcd2004DomainModel;
    }

    void I2cContext::SetLcd2004DomainModel(
        std::unique_ptr<M40::I2c::Lcd2004DomainModel> model)
    {
        _lcd2004DomainModel = std::move(model);
    }

    // Device models

    M50::IDeviceModel& I2cContext::GetDs3231BaseDeviceModel()
    {
        return *_ds3231DeviceModel;
    }

    M50::I2c::Ds3231DeviceModel& I2cContext::GetDs3231DeviceModel()
    {
        return *_ds3231DeviceModel;
    }

    void I2cContext::SetDs3231DeviceModel(
        std::unique_ptr<M50::I2c::Ds3231DeviceModel> deviceModel)
    {
        _ds3231DeviceModel = std::move(deviceModel);
    }

    M50::IDeviceModel& I2cContext::GetLcd2004BaseDeviceModel()
    {
        return *_lcd2004DeviceModel;
    }

    M50::I2c::ILcd2004DeviceModel& I2cContext::GetLcd2004DeviceModel()
    {
        return *_lcd2004DeviceModel;
    }

    void I2cContext::SetLcd2004DeviceModel(
        std::unique_ptr<M50::I2c::Lcd2004DeviceModel> deviceModel)
    {
        _lcd2004DeviceModel = std::move(deviceModel);
    }

    M50::IDeviceModel& I2cContext::GetMcp23017BaseDeviceModel()
    {
        return *_mcp23017DeviceModel;
    }

    M50::I2c::IMcp23017DeviceModel& I2cContext::GetMcp23017DeviceModel()
    {
        return *_mcp23017DeviceModel;
    }

    void I2cContext::SetMcp23017DeviceModel(
        std::unique_ptr<M50::I2c::Mcp23017DeviceModel> deviceModel)
    {
        _mcp23017DeviceModel = std::move(deviceModel);
    }

    // Device drivers

    M60::I2c::II2cDeviceDriver& I2cContext::GetI2cDeviceDriver()
    {
        return *_i2cDeviceDriver;
    }

    void I2cContext::SetI2cDeviceDriver(
        std::unique_ptr<M60::I2c::I2cDeviceDriver> i2cDeviceDriver)
    {
        _i2cDeviceDriver = std::move(i2cDeviceDriver);
    }

    M60::I2c::IDs3231DeviceDriver& I2cContext::GetDs3231DeviceDriver()
    {
        return *_ds3231DeviceDriver;
    }

    void I2cContext::SetDs3231DeviceDriver(
        std::unique_ptr<M60::I2c::Ds3231DeviceDriver> deviceDriver)
    {
        _ds3231DeviceDriver = std::move(deviceDriver);
    }

    M60::I2c::ILcd2004DeviceDriver& I2cContext::GetLcd2004DeviceDriver()
    {
        return *_lcd2004DeviceDriver;
    }

    void I2cContext::SetLcd2004DeviceDriver(
        std::unique_ptr<M60::I2c::Lcd2004DeviceDriver> deviceDriver)
    {
        _lcd2004DeviceDriver = std::move(deviceDriver);
    }

    M60::I2c::IMcp23017DeviceDriver& I2cContext::GetMcp23017DeviceDriver()
    {
        return *_mcp23017DeviceDriver;
    }

    void I2cContext::SetMcp23017DeviceDriver(
        std::unique_ptr<M60::I2c::Mcp23017DeviceDriver> deviceDriver)
    {
        _mcp23017DeviceDriver = std::move(deviceDriver);
    }

    // Task device drivers delegate

    M60::I2c::I2cTaskDeviceDriversDelegate& 
    I2cContext::GetTaskDeviceDriversDelegate()
    {
        return *_taskDeviceDriversDelegate;
    }

    void I2cContext::SetTaskDeviceDriversDelegate(
        std::unique_ptr<M60::I2c::I2cTaskDeviceDriversDelegate>
            taskDeviceDriversDelegate)
    {
        _taskDeviceDriversDelegate = std::move(taskDeviceDriversDelegate);
    }
} // namespace M10::I2c
