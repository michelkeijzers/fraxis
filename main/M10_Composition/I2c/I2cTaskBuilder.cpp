// @file I2cTaskBuilder.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2cTaskBuilder.hpp"
#include "../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../M00_System/Tasks/I2cTask.hpp"
#include "../../M00_System/WatchDog.hpp"
#include "../../M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../M40_DomainModels/I2c/DateTime/DateTimeDomainModel.hpp"
#include "../../M40_DomainModels/I2c/I2cInputQueueWriter.hpp"
#include "../../M40_DomainModels/I2c/I2cOutputQueueReader.hpp"
#include "../../M40_DomainModels/I2c/IoPins/IoPinsDomainModel.hpp"
#include "../../M40_DomainModels/I2c/IoPins/Joystick.hpp"
#include "../../M40_DomainModels/I2c/IoPins/Led.hpp"
#include "../../M40_DomainModels/I2c/IoPins/SystemButton.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../../M50_DeviceModels/DeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Ds3231/IDs3231DeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Lcd2004/ILcd2004DeviceModel.hpp"
#include "../../M50_DeviceModels/I2c/Mcp23017/IMcp23017DeviceModel.hpp"
#include "../../M60_DeviceDrivers/I2c/Ds3231/IDs3231DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/I2cDeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/I2cTaskDeviceDriversDelegate.hpp"
#include "../../M60_DeviceDrivers/I2c/Lcd2004/ILcd2004DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/Mcp23017/IMcp23017DeviceDriver.hpp"
#include "../../M80_Services/I2cService/I2cService.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M81_RtosServices/RtosService/IRtosService.hpp"
#include "I2cContext.hpp"
#include <memory>
#include <utility>

namespace M10::I2c
{
    void I2cTaskBuilder::Build(
        I2cContext& context, WatchDog& watchDog,
        M80::GpioService::IGpioService& gpioService,
        M80::I2cService::II2cService& i2cService,
        M81::RtosService::IRtosService& rtosService,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities)
    {
        context.SetI2cDeviceDriver(std::make_unique<M60::I2c::I2cDeviceDriver>(
            DeviceSettings::I2C_PORT, DeviceSettings::PIN_I2C_SDA,
            DeviceSettings::PIN_I2C_SCL, DeviceSettings::I2C_FREQUENCY,
            i2cService, assert));

        std::unique_ptr<M81::RtosQueue::RtosQueue> rtosInputQueue =
            rtosService.CreateQueue(
                M30::I2c::I2cInputQueue::MESSAGE_QUEUE_LENGTH,
                M30::I2c::I2cInputQueue::MESSAGE_QUEUE_ITEM_SIZE);
        context.SetInputQueue(
            std::make_unique<M30::I2c::I2cInputQueue>(*rtosInputQueue));
        context.SetRtosInputQueue(std::move(rtosInputQueue));

        std::unique_ptr<M81::RtosQueue::RtosQueue> rtosOutputQueue =
            rtosService.CreateQueue(
                M30::I2c::I2cOutputQueue::MESSAGE_QUEUE_LENGTH,
                M30::I2c::I2cOutputQueue::MESSAGE_QUEUE_ITEM_SIZE);
        context.SetOutputQueue(
            std::make_unique<M30::I2c::I2cOutputQueue>(*rtosOutputQueue));
        context.SetRtosOutputQueue(std::move(rtosOutputQueue));

        context.SetDs3231DeviceModel(
            std::make_unique<M50::I2c::Ds3231DeviceModel>(
                assert, log, stringUtilities));

        context.SetLcd2004DeviceModel(
            std::make_unique<M50::I2c::Lcd2004DeviceModel>(
                DeviceSettings::I2C_ADDRESS_LCD2004, assert, log,
                containerUtilities, stringUtilities));

        std::list inputBits = // uint8_t
            {DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_UP,
             DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN,
             DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT,
             DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT,
             DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON,
             DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP,
             DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN,
             DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT,
             DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT,
             DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON,
             DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON};

        context.SetMcp23017DeviceModel(
            std::make_unique<M50::I2c::Mcp23017DeviceModel>(
                DeviceSettings::I2C_ADDRESS_MCP23017, inputBits, assert, log,
                stringUtilities));

        context.SetDs3231DeviceDriver(
            std::make_unique<M60::I2c::Ds3231DeviceDriver>(
                DeviceSettings::I2C_ADDRESS_DS3231,
                context.GetDs3231BaseDeviceModel(),
                context.GetDs3231DeviceModel(), context.GetI2cDeviceDriver(),
                assert, log, stringUtilities));

        // The model refers back to the driver, so link it after the driver
        // exists.
        context.GetDs3231DeviceModel().SetDeviceDriver(
            context.GetDs3231DeviceDriver());

        context.SetLcd2004DeviceDriver(
            std::make_unique<M60::I2c::Lcd2004DeviceDriver>(
                context.GetLcd2004BaseDeviceModel(),
                context.GetLcd2004DeviceModel(), context.GetI2cDeviceDriver(),
                assert, stringUtilities));

        context.SetMcp23017DeviceDriver(
            std::make_unique<M60::I2c::Mcp23017DeviceDriver>(
                context.GetMcp23017BaseDeviceModel(),
                context.GetMcp23017DeviceModel(), context.GetI2cDeviceDriver(),
                true, DeviceSettings::PIN_MCP23017_INTERRUPT, gpioService,
                assert, stringUtilities));

        context.SetDateTimeDomainModel(
            std::make_unique<M40::I2c::DateTimeDomainModel>(
                context.GetDs3231BaseDeviceModel(),
                context.GetDs3231DeviceModel(), assert, log));

        context.SetLcd2004DomainModel(
            std::make_unique<M40::I2c::Lcd2004DomainModel>(
                context.GetLcd2004BaseDeviceModel(),
                context.GetLcd2004DeviceModel(), assert, log));

        M40::I2c::IoPinsDomainModel::JoystickArray joystickArray;
        joystickArray[static_cast<std::size_t>(
            M30::Types::EJoystickId::Player1)] =
            std::make_unique<M40::I2c::Joystick>(
                context.GetMcp23017DeviceModel(),
                M30::Types::EJoystickId::Player1);
        joystickArray[static_cast<std::size_t>(
            M30::Types::EJoystickId::Player2)] =
            std::make_unique<M40::I2c::Joystick>(
                context.GetMcp23017DeviceModel(),
                M30::Types::EJoystickId::Player2);

        M40::I2c::IoPinsDomainModel::LedArray ledArray{};
        ledArray[static_cast<std::size_t>(M30::Types::ELedId::Player1)] =
            std::make_unique<M40::I2c::Led>(assert,
                                            context.GetMcp23017DeviceModel(),
                                            M30::Types::ELedId::Player1);
        ledArray[static_cast<std::size_t>(M30::Types::ELedId::Player2)] =
            std::make_unique<M40::I2c::Led>(assert,
                                            context.GetMcp23017DeviceModel(),
                                            M30::Types::ELedId::Player2);
        ledArray[static_cast<std::size_t>(M30::Types::ELedId::PlayPause)] =
            std::make_unique<M40::I2c::Led>(assert,
                                            context.GetMcp23017DeviceModel(),
                                            M30::Types::ELedId::PlayPause);
        ledArray[static_cast<std::size_t>(M30::Types::ELedId::Select)] =
            std::make_unique<M40::I2c::Led>(assert,
                                            context.GetMcp23017DeviceModel(),
                                            M30::Types::ELedId::Select);
        ledArray[static_cast<std::size_t>(M30::Types::ELedId::Setup)] =
            std::make_unique<M40::I2c::Led>(assert,
                                            context.GetMcp23017DeviceModel(),
                                            M30::Types::ELedId::Setup);

        auto systemButton = std::make_unique<M40::I2c::SystemButton>(
            context.GetMcp23017DeviceModel());

        context.SetIoPinsDomainModel(
            std::make_unique<M40::I2c::IoPinsDomainModel>(
                context.GetMcp23017DeviceModel(),
                context.GetMcp23017BaseDeviceModel(), joystickArray, ledArray,
                std::move(systemButton), assert, log));

        context.SetOutputQueueReader(
            std::make_unique<M40::I2c::I2cOutputQueueReader>(
                assert, log, stringUtilities, context.GetOutputQueue(),
                context.GetLcd2004DomainModel(),
                context.GetIoPinsDomainModel()));

        context.SetInputQueueWriter(
            std::make_unique<M40::I2c::I2cInputQueueWriter>(
                assert, log, stringUtilities, context.GetInputQueue(),
                context.GetIoPinsDomainModel()));

        context.SetTaskDeviceDriversDelegate(
            std::make_unique<M60::I2c::I2cTaskDeviceDriversDelegate>(
                context.GetInputQueueWriter(), context.GetIoPinsDomainModel(),
                context.GetMcp23017DeviceModel(),
                context.GetLcd2004DeviceDriver(),
                context.GetMcp23017DeviceDriver(), assert, log, timeUtilities));

        CreateTask(context, watchDog, rtosService, assert, log);
    }

    void I2cTaskBuilder::CreateTask(
        I2cContext& context, WatchDog& watchDog,
        M81::RtosService::IRtosService& rtosService,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    {
        constexpr const char *TASK_NAME = "I2C Task";
        constexpr uint16_t TASK_STACK_SIZE = 4096;
        constexpr uint8_t TASK_PRIORITY = 3;
        constexpr uint8_t TASK_CORE = 1;

        context.SetTask(std::make_unique<I2cTask>(
            context.GetOutputQueueReader(),
            context.GetTaskDeviceDriversDelegate(), watchDog, assert, log));

        std::unique_ptr<M81::RtosTask::IRtosTask> rtosTask =
            rtosService.CreateTask(
                I2cTask::TaskEntry, TASK_NAME, TASK_STACK_SIZE, TASK_PRIORITY,
                TASK_CORE, &(context.GetTask()));

        context.GetTask().SetRtosTask(std::move(rtosTask));
        const M00::WatchDog::TaskQueueInfo queues[] =
        {
            {
                "I2CO",
                static_cast<uint16_t>(
                    M30::I2c::I2cOutputQueue::MESSAGE_QUEUE_LENGTH)
            }
        };
        watchDog.RegisterTaskInfo(
            M30::Types::ETaskId::I2cTask,
            TASK_PRIORITY, TASK_CORE, TASK_STACK_SIZE, queues);
        context.GetLcd2004DeviceDriver().SetRtosTask(
            context.GetTask().GetRtosTask());
    }
} // namespace M10::I2c
