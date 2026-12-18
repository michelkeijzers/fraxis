// @file I2cContext.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M40_DomainModels/I2c/I2cInputQueueWriter.hpp"
#include "../../M40_DomainModels/I2c/I2cOutputQueueReader.hpp"
#include "../../M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/I2cDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/Mcp23017/Mcp23017DeviceDriver.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"

#include <memory>

namespace M00::Tasks
{
class I2cTask;
}

namespace M30::I2c
{
    class I2cInputQueue;
}
namespace M30::I2c
{
    class I2cOutputQueue;
}

namespace M40::I2c
{
    class I2cOutputQueueReader;
    class I2c;
    class DateTimeDomainModel;
    class IoPinsDomainModel;
    class Lcd2004DomainModel;
} // namespace M40::I2c

namespace M50
{
    class IDeviceModel;
}

namespace M50::I2c
{
    class IDs3231DeviceModel;
    class Ds3231DeviceModel;
    class ILcd2004DeviceModel;
    class Lcd2004DeviceModel;
    class IMcp23017DeviceModel;
    class Mcp23017DeviceModel;
} // namespace M50::I2c

namespace M60::I2c
{
    class I2cDeviceDriver;
    class IDs3231DeviceDriver;
    class Ds3231DeviceDriver;
    class ILcd2004DeviceDriver;
    class Lcd2004DeviceDriver;
    class IMcp23017DeviceDriver;
    class Mcp23017DeviceDriver;
    class I2cTaskDeviceDriversDelegate;
} // namespace M60::I2c

namespace M80::I2cService
{
    class I2cService;
};

namespace M81::RtosQueue
{
    class IRtosQueue;
};

namespace M10::I2c
{
using M00::Tasks::I2cTask;

    class I2cContext
    {
    public:
        // Constructors/destructor

        I2cContext();

        ~I2cContext();

        // Initialization

        void Initialize();

        // Task

        I2cTask& GetTask();

        void SetTask(std::unique_ptr<I2cTask> task);

        // Queues

        M30::I2c::I2cInputQueue& GetInputQueue();

        M30::I2c::I2cOutputQueue& GetOutputQueue();

        void SetInputQueue(
            std::unique_ptr<M30::I2c::I2cInputQueue> queue);

        void SetRtosInputQueue(
            std::unique_ptr<M81::RtosQueue::RtosQueue> queue);

        void SetOutputQueue(std::unique_ptr<M30::I2c::I2cOutputQueue> queue);

        void SetRtosOutputQueue(
            std::unique_ptr<M81::RtosQueue::RtosQueue> queue);

        // M30::Queue readers/writers

        M40::I2c::I2cInputQueueWriter& GetInputQueueWriter();

        void SetInputQueueWriter(
            std::unique_ptr<M40::I2c::I2cInputQueueWriter> inputQueueWriter);

        M40::I2c::I2cOutputQueueReader& GetOutputQueueReader();

        void SetOutputQueueReader(
            std::unique_ptr<M40::I2c::I2cOutputQueueReader> outputQueueReader);

        // Domain models

        M40::I2c::DateTimeDomainModel& GetDateTimeDomainModel();

        void SetDateTimeDomainModel(
            std::unique_ptr<M40::I2c::DateTimeDomainModel> model);

        M40::I2c::IoPinsDomainModel& GetIoPinsDomainModel();

        void SetIoPinsDomainModel(
            std::unique_ptr<M40::I2c::IoPinsDomainModel> model);

        M40::I2c::Lcd2004DomainModel& GetLcd2004DomainModel();

        void SetLcd2004DomainModel(
            std::unique_ptr<M40::I2c::Lcd2004DomainModel> model);

        // Device models

        M50::IDeviceModel& GetDs3231BaseDeviceModel();

        M50::I2c::IDs3231DeviceModel& GetDs3231DeviceModel();

        void SetDs3231DeviceModel(
            std::unique_ptr<M50::I2c::Ds3231DeviceModel> deviceModel);

        M50::IDeviceModel& GetLcd2004BaseDeviceModel();

        M50::I2c::ILcd2004DeviceModel& GetLcd2004DeviceModel();

        void SetLcd2004DeviceModel(
            std::unique_ptr<M50::I2c::Lcd2004DeviceModel> deviceModel);

        M50::IDeviceModel& GetMcp23017BaseDeviceModel();

        M50::I2c::IMcp23017DeviceModel& GetMcp23017DeviceModel();

        void SetMcp23017DeviceModel(
            std::unique_ptr<M50::I2c::Mcp23017DeviceModel> deviceModel);

        // Device drivers

        M60::I2c::II2cDeviceDriver& GetI2cDeviceDriver();

        void SetI2cDeviceDriver(
            std::unique_ptr<M60::I2c::I2cDeviceDriver> deviceDriver);

        M60::I2c::IDs3231DeviceDriver& GetDs3231DeviceDriver();

        void SetDs3231DeviceDriver(
            std::unique_ptr<M60::I2c::Ds3231DeviceDriver> deviceDriver);

        M60::I2c::ILcd2004DeviceDriver& GetLcd2004DeviceDriver();

        void SetLcd2004DeviceDriver(
            std::unique_ptr<M60::I2c::Lcd2004DeviceDriver> deviceDriver);

        M60::I2c::IMcp23017DeviceDriver& GetMcp23017DeviceDriver();

        void SetMcp23017DeviceDriver(
            std::unique_ptr<M60::I2c::Mcp23017DeviceDriver> deviceDriver);

        // Task device drivers delegate

        M60::I2c::I2cTaskDeviceDriversDelegate& GetTaskDeviceDriversDelegate();

        void SetTaskDeviceDriversDelegate(
            std::unique_ptr<M60::I2c::I2cTaskDeviceDriversDelegate>
                taskDeviceDriversDelegate);

    private:
        // Task

        std::unique_ptr<I2cTask> _task;

        // Queues

        std::unique_ptr<M30::I2c::I2cInputQueue> _inputQueue;

        std::unique_ptr<M81::RtosQueue::RtosQueue> _rtosInputQueue;

        std::unique_ptr<M30::I2c::I2cOutputQueue> _outputQueue;

        std::unique_ptr<M81::RtosQueue::RtosQueue> _rtosOutputQueue;

        // Readers/Writers

        std::unique_ptr<M40::I2c::I2cInputQueueWriter> _inputQueueWriter;

        std::unique_ptr<M40::I2c::I2cOutputQueueReader> _outputQueueReader;

        // Domain models

        std::unique_ptr<M40::I2c::DateTimeDomainModel> _dateTimeDomainModel;

        std::unique_ptr<M40::I2c::Lcd2004DomainModel> _lcd2004DomainModel;

        std::unique_ptr<M40::I2c::IoPinsDomainModel> _ioPinsDomainModel;

        // Device models

        std::unique_ptr<M50::I2c::Ds3231DeviceModel> _ds3231DeviceModel;

        std::unique_ptr<M50::I2c::Lcd2004DeviceModel> _lcd2004DeviceModel;

        std::unique_ptr<M50::I2c::Mcp23017DeviceModel> _mcp23017DeviceModel;

        // Device Drivers

        std::unique_ptr<M60::I2c::I2cDeviceDriver> _i2cDeviceDriver;

        std::unique_ptr<M60::I2c::Ds3231DeviceDriver> _ds3231DeviceDriver;

        std::unique_ptr<M60::I2c::Lcd2004DeviceDriver> _lcd2004DeviceDriver;

        std::unique_ptr<M60::I2c::Mcp23017DeviceDriver> _mcp23017DeviceDriver;

        // Task device drivers delegates

        std::unique_ptr<M60::I2c::I2cTaskDeviceDriversDelegate>
            _taskDeviceDriversDelegate;

        // Service

        std::unique_ptr<M80::I2cService::I2cService> _i2cService;
    };
} // namespace M10::I2c
