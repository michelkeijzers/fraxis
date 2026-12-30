// @file I2cContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M10_Composition/I2c/I2cContext.hpp"
#include "../../../main/M00_System/DeviceSettings.hpp"
#include "../../../main/M00_System/Tasks/I2cTask.hpp"
#include "../../../main/M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../../main/M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../../main/M30_Messages/Types.hpp"
#include "../../../main/M40_DomainModels/I2c/DateTime/DateTimeDomainModel.hpp"
#include "../../../main/M40_DomainModels/I2c/I2cInputQueueWriter.hpp"
#include "../../../main/M40_DomainModels/I2c/I2cOutputQueueReader.hpp"
#include "../../../main/M40_DomainModels/I2c/IoPins/IoPinsDomainModel.hpp"
#include "../../../main/M40_DomainModels/I2c/IoPins/Joystick.hpp"
#include "../../../main/M40_DomainModels/I2c/IoPins/Led.hpp"
#include "../../../main/M40_DomainModels/I2c/IoPins/SystemButton.hpp"
#include "../../../main/M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../../../main/M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.hpp"
#include "../../../main/M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../../../main/M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../../main/M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"
#include "../../../main/M60_DeviceDrivers/I2c/I2cDeviceDriver.hpp"
#include "../../../main/M60_DeviceDrivers/I2c/I2cTaskDeviceDriversDelegate.hpp"
#include "../../../main/M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.hpp"
#include "../../../main/M60_DeviceDrivers/I2c/Mcp23017/Mcp23017DeviceDriver.hpp"
#include "M10TestDoubles.hpp"
#include <cstddef>
#include <list>
#include <memory>
#include <utility>

namespace M10::CompositionTests
{
    TEST(I2cContextTest, SettersStoreInstances)
    {
        M10::UnitTests::TestEnvironment env;

        std::list<uint8_t> inputBits{ 0, 1, 2 };

        auto inputQueue = std::make_unique<M30::I2c::I2cInputQueue>(
            env.rtosQueue);
        auto outputQueue = std::make_unique<M30::I2c::I2cOutputQueue>(
            env.rtosQueue);

        auto ds3231DeviceModel =
            std::make_unique<M50::I2c::Ds3231DeviceModel>(
                env.assertion, env.log, env.stringUtilities);
        auto lcd2004DeviceModel =
            std::make_unique<M50::I2c::Lcd2004DeviceModel>(
                M00::DeviceSettings::I2C_ADDRESS_LCD2004, env.assertion,
                env.log, env.containerUtilities, env.stringUtilities);
        auto mcp23017DeviceModel =
            std::make_unique<M50::I2c::Mcp23017DeviceModel>(
                M00::DeviceSettings::I2C_ADDRESS_MCP23017, inputBits,
                env.assertion, env.log, env.stringUtilities);

        auto i2cDeviceDriver =
            std::make_unique<M60::I2c::I2cDeviceDriver>(
                M00::DeviceSettings::I2C_PORT,
                M00::DeviceSettings::PIN_I2C_SDA,
                M00::DeviceSettings::PIN_I2C_SCL,
                M00::DeviceSettings::I2C_FREQUENCY, env.i2c,
                env.assertion);
        auto ds3231DeviceDriver =
            std::make_unique<M60::I2c::Ds3231DeviceDriver>(
                M00::DeviceSettings::I2C_ADDRESS_DS3231,
                *ds3231DeviceModel, *ds3231DeviceModel, *i2cDeviceDriver,
                env.assertion, env.log, env.stringUtilities);
        auto lcd2004DeviceDriver =
            std::make_unique<M60::I2c::Lcd2004DeviceDriver>(
                *lcd2004DeviceModel, *lcd2004DeviceModel, *i2cDeviceDriver,
                env.assertion, env.stringUtilities);
        auto mcp23017DeviceDriver =
            std::make_unique<M60::I2c::Mcp23017DeviceDriver>(
                *mcp23017DeviceModel, *mcp23017DeviceModel,
                *i2cDeviceDriver, true,
                M00::DeviceSettings::PIN_MCP23017_INTERRUPT, env.gpio,
                env.assertion, env.stringUtilities);

        ds3231DeviceModel->SetDeviceDriver(*ds3231DeviceDriver);

        auto dateTimeDomainModel =
            std::make_unique<M40::I2c::DateTimeDomainModel>(
                *ds3231DeviceModel, *ds3231DeviceModel, env.assertion,
                env.log);
        auto lcd2004DomainModel =
            std::make_unique<M40::I2c::Lcd2004DomainModel>(
                *lcd2004DeviceModel, *lcd2004DeviceModel, env.assertion,
                env.log);

        M40::I2c::IoPinsDomainModel::JoystickArray joystickArray;
        joystickArray[static_cast<std::size_t>(
            M30::Types::EJoystickId::Player1)] =
            std::make_unique<M40::I2c::Joystick>(
                *mcp23017DeviceModel, M30::Types::EJoystickId::Player1);
        joystickArray[static_cast<std::size_t>(
            M30::Types::EJoystickId::Player2)] =
            std::make_unique<M40::I2c::Joystick>(
                *mcp23017DeviceModel, M30::Types::EJoystickId::Player2);

        M40::I2c::IoPinsDomainModel::LedArray ledArray{};
        ledArray[static_cast<std::size_t>(M30::Types::ELedId::Player1)] =
            std::make_unique<M40::I2c::Led>(
                env.assertion, *mcp23017DeviceModel,
                M30::Types::ELedId::Player1);
        ledArray[static_cast<std::size_t>(M30::Types::ELedId::Player2)] =
            std::make_unique<M40::I2c::Led>(
                env.assertion, *mcp23017DeviceModel,
                M30::Types::ELedId::Player2);
        ledArray[static_cast<std::size_t>(M30::Types::ELedId::PlayPause)] =
            std::make_unique<M40::I2c::Led>(
                env.assertion, *mcp23017DeviceModel,
                M30::Types::ELedId::PlayPause);
        ledArray[static_cast<std::size_t>(M30::Types::ELedId::Select)] =
            std::make_unique<M40::I2c::Led>(
                env.assertion, *mcp23017DeviceModel,
                M30::Types::ELedId::Select);
        ledArray[static_cast<std::size_t>(M30::Types::ELedId::Setup)] =
            std::make_unique<M40::I2c::Led>(
                env.assertion, *mcp23017DeviceModel,
                M30::Types::ELedId::Setup);

        auto systemButton = std::make_unique<M40::I2c::SystemButton>(
            *mcp23017DeviceModel);

        auto ioPinsDomainModel =
            std::make_unique<M40::I2c::IoPinsDomainModel>(
                *mcp23017DeviceModel, *mcp23017DeviceModel, joystickArray,
                ledArray, std::move(systemButton), env.assertion, env.log);

        auto inputQueueWriter =
            std::make_unique<M40::I2c::I2cInputQueueWriter>(
                env.assertion, env.log, env.stringUtilities, *inputQueue,
                *ioPinsDomainModel);
        auto outputQueueReader =
            std::make_unique<M40::I2c::I2cOutputQueueReader>(
                env.assertion, env.log, env.stringUtilities, *outputQueue,
                *lcd2004DomainModel, *ioPinsDomainModel);

        auto delegate =
            std::make_unique<M60::I2c::I2cTaskDeviceDriversDelegate>(
                *inputQueueWriter, *ioPinsDomainModel,
                *mcp23017DeviceModel, *lcd2004DeviceDriver,
                *mcp23017DeviceDriver, env.assertion, env.log,
                env.timeUtilities);

        auto task = std::make_unique<M00::Tasks::I2cTask>(
            *outputQueueReader, *delegate, env.watchDog, env.assertion,
            env.log);

        M30::I2c::I2cInputQueue* inputQueuePtr = inputQueue.get();
        M30::I2c::I2cOutputQueue* outputQueuePtr = outputQueue.get();
        M50::I2c::Ds3231DeviceModel* ds3231DeviceModelPtr =
            ds3231DeviceModel.get();
        M50::I2c::Lcd2004DeviceModel* lcd2004DeviceModelPtr =
            lcd2004DeviceModel.get();
        M50::I2c::Mcp23017DeviceModel* mcp23017DeviceModelPtr =
            mcp23017DeviceModel.get();
        M60::I2c::I2cDeviceDriver* i2cDeviceDriverPtr =
            i2cDeviceDriver.get();
        M60::I2c::Ds3231DeviceDriver* ds3231DeviceDriverPtr =
            ds3231DeviceDriver.get();
        M60::I2c::Lcd2004DeviceDriver* lcd2004DeviceDriverPtr =
            lcd2004DeviceDriver.get();
        M60::I2c::Mcp23017DeviceDriver* mcp23017DeviceDriverPtr =
            mcp23017DeviceDriver.get();
        M40::I2c::DateTimeDomainModel* dateTimeDomainModelPtr =
            dateTimeDomainModel.get();
        M40::I2c::Lcd2004DomainModel* lcd2004DomainModelPtr =
            lcd2004DomainModel.get();
        M40::I2c::IoPinsDomainModel* ioPinsDomainModelPtr =
            ioPinsDomainModel.get();
        M40::I2c::I2cInputQueueWriter* inputQueueWriterPtr =
            inputQueueWriter.get();
        M40::I2c::I2cOutputQueueReader* outputQueueReaderPtr =
            outputQueueReader.get();
        M60::I2c::I2cTaskDeviceDriversDelegate* delegatePtr =
            delegate.get();
        M00::Tasks::I2cTask* taskPtr = task.get();

        M10::I2c::I2cContext context;
        context.SetInputQueue(std::move(inputQueue));
        context.SetRtosInputQueue(
            std::make_unique<M81::RtosQueue::WindowsRtosQueue>(
                env.assertion, 2, sizeof(uint32_t)));
        context.SetOutputQueue(std::move(outputQueue));
        context.SetRtosOutputQueue(
            std::make_unique<M81::RtosQueue::WindowsRtosQueue>(
                env.assertion, 2, sizeof(uint32_t)));
        context.SetInputQueueWriter(std::move(inputQueueWriter));
        context.SetOutputQueueReader(std::move(outputQueueReader));
        context.SetDateTimeDomainModel(std::move(dateTimeDomainModel));
        context.SetLcd2004DomainModel(std::move(lcd2004DomainModel));
        context.SetIoPinsDomainModel(std::move(ioPinsDomainModel));
        context.SetDs3231DeviceModel(std::move(ds3231DeviceModel));
        context.SetLcd2004DeviceModel(std::move(lcd2004DeviceModel));
        context.SetMcp23017DeviceModel(std::move(mcp23017DeviceModel));
        context.SetI2cDeviceDriver(std::move(i2cDeviceDriver));
        context.SetDs3231DeviceDriver(std::move(ds3231DeviceDriver));
        context.SetLcd2004DeviceDriver(std::move(lcd2004DeviceDriver));
        context.SetMcp23017DeviceDriver(std::move(mcp23017DeviceDriver));
        context.SetTaskDeviceDriversDelegate(std::move(delegate));
        context.SetTask(std::move(task));

        EXPECT_EQ(&context.GetInputQueue(), inputQueuePtr);
        EXPECT_EQ(&context.GetOutputQueue(), outputQueuePtr);
        EXPECT_EQ(&context.GetInputQueueWriter(), inputQueueWriterPtr);
        EXPECT_EQ(&context.GetOutputQueueReader(), outputQueueReaderPtr);
        EXPECT_EQ(
            &context.GetDateTimeDomainModel(), dateTimeDomainModelPtr);
        EXPECT_EQ(
            &context.GetLcd2004DomainModel(), lcd2004DomainModelPtr);
        EXPECT_EQ(&context.GetIoPinsDomainModel(), ioPinsDomainModelPtr);
        EXPECT_EQ(
            &context.GetDs3231BaseDeviceModel(),
            static_cast<M50::IDeviceModel*>(ds3231DeviceModelPtr));
        EXPECT_EQ(
            &context.GetDs3231DeviceModel(), ds3231DeviceModelPtr);
        EXPECT_EQ(
            &context.GetLcd2004BaseDeviceModel(),
            static_cast<M50::IDeviceModel*>(lcd2004DeviceModelPtr));
        EXPECT_EQ(
            &context.GetLcd2004DeviceModel(),
            static_cast<M50::I2c::ILcd2004DeviceModel*>(
                lcd2004DeviceModelPtr));
        EXPECT_EQ(
            &context.GetMcp23017BaseDeviceModel(),
            static_cast<M50::IDeviceModel*>(mcp23017DeviceModelPtr));
        EXPECT_EQ(
            &context.GetMcp23017DeviceModel(),
            static_cast<M50::I2c::IMcp23017DeviceModel*>(
                mcp23017DeviceModelPtr));
        EXPECT_EQ(
            &context.GetI2cDeviceDriver(),
            static_cast<M60::I2c::II2cDeviceDriver*>(
                i2cDeviceDriverPtr));
        EXPECT_EQ(
            &context.GetDs3231DeviceDriver(),
            static_cast<M60::I2c::IDs3231DeviceDriver*>(
                ds3231DeviceDriverPtr));
        EXPECT_EQ(
            &context.GetLcd2004DeviceDriver(),
            static_cast<M60::I2c::ILcd2004DeviceDriver*>(
                lcd2004DeviceDriverPtr));
        EXPECT_EQ(
            &context.GetMcp23017DeviceDriver(),
            static_cast<M60::I2c::IMcp23017DeviceDriver*>(
                mcp23017DeviceDriverPtr));
        EXPECT_EQ(&context.GetTaskDeviceDriversDelegate(), delegatePtr);
        EXPECT_EQ(&context.GetTask(), taskPtr);
    }
}
