// @file I2cInputQueueWriter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"
#include "../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include <cstdint>
#include <string>

namespace M30::I2c { class I2cInputQueue; }

namespace M40::I2c
{
    class IoPinsDomainModel;
    class IJoystick;
    class ISystemButton;

    class I2cInputQueueWriter : public M30::QueueProcessor
    {
    public:

        I2cInputQueueWriter(
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities,
            M30::I2c::I2cInputQueue& i2cInputQueue, 
            IoPinsDomainModel& ioPins);

        I2cInputQueueWriter(
            const I2cInputQueueWriter&) = delete;
    
        I2cInputQueueWriter& operator=(
            const I2cInputQueueWriter&) = delete;
    
        I2cInputQueueWriter(
            I2cInputQueueWriter&&) = delete;
    
        I2cInputQueueWriter& operator=(
            I2cInputQueueWriter&&) = delete;

        ~I2cInputQueueWriter() override = default;

        void SendMessages();

    private:
        M30::I2c::I2cInputQueue& GetI2cInputQueue();

        void SendJoystickMessages(
            IJoystick& joystick);

        void SendSystemButtonMessage(
            ISystemButton& systemButton);

        void SendPhysicalInputMessages();

        IoPinsDomainModel& _ioPins;
    };
}
