// @file I2cInputQueueWriter.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2cInputQueueWriter.hpp"
#include "IoPins/IoPinsDomainModel.hpp"
#include "IoPins/IJoystick.hpp"
#include "IoPins/SystemButton.hpp"
#include "IoPins/PhysicalInputs.hpp"
#include "../../M30_Messages/I2c/I2cInputQueue.hpp"   
#include "../../M90_Utilities/Log/Log.hpp" 

namespace M40::I2c
{
    I2cInputQueueWriter::I2cInputQueueWriter(
        M90::Assert::IAssert& assert, M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M30::I2c::I2cInputQueue& i2cInputQueue,
        IoPinsDomainModel& ioPins)
    :
        M30::QueueProcessor(assert, log, stringUtilities), 
        
        _ioPins(ioPins)
    {
        SetQueue(i2cInputQueue);
    }

    M30::I2c::I2cInputQueue& I2cInputQueueWriter::GetI2cInputQueue()
    {
        return static_cast<M30::I2c::I2cInputQueue& >(GetQueue());
    }

    void I2cInputQueueWriter::SendMessages()
    {
        SendJoystickMessages(_ioPins.GetJoystick(M30::Types::EJoystickId::Player1));
        SendJoystickMessages(_ioPins.GetJoystick(M30::Types::EJoystickId::Player2));
        SendSystemButtonMessage(_ioPins.GetSystemButton());
        SendPhysicalInputMessages();
    }

    void I2cInputQueueWriter::SendJoystickMessages(IJoystick& joystick)
    {
        if (joystick.GetButtonStateDirty().IsDirty())
        {
            M30::I2c::I2cInputQueue::Message message{};
            message.type = M30::I2c::I2cInputQueue::Message::EType::JoystickButton;
            message.joystickButton.id = joystick.GetId();
            message.joystickButton.pressed = joystick.GetButtonState();
            if (SendMessage(&message))
            {
                joystick.GetButtonStateDirty().ClearDirty();
            }
        }

        if (joystick.GetDirectionDirty().IsDirty())
        {
            M30::I2c::I2cInputQueue::Message message{};
            message.type = M30::I2c::I2cInputQueue::Message::EType::JoystickDirection;
            message.joystickDirection.id = joystick.GetId();
            message.joystickDirection.direction = joystick.GetDirection();
            if (SendMessage(&message))
            {
                joystick.GetDirectionDirty().ClearDirty();
            }
        }
    }

    void I2cInputQueueWriter::SendSystemButtonMessage(
        ISystemButton& systemButton)
    {
        M90::Dirty::Dirty& dirty = systemButton.GetStateDirty();
        if (dirty.IsDirty())
        {
            M30::I2c::I2cInputQueue::Message message{};
            message.type = M30::I2c::I2cInputQueue::Message::EType::SystemButton;
            message.systemButton.pressed = systemButton.GetState();
            if (SendMessage(&message))
            {
                dirty.ClearDirty();
            }
        }
    }
    void I2cInputQueueWriter::SendPhysicalInputMessages()
    {
        PhysicalInputs& inputs = _ioPins.GetPhysicalInputs();
        for (std::size_t index = 0; index < PhysicalInputs::NUMBER_OF_INPUTS;
            ++index)
        {
            const auto id = static_cast<M30::Types::EInputId>(index);
            M90::Dirty::Dirty& dirty = inputs.GetStateDirty(id);
            if (!dirty.IsDirty())
            {
                continue;
            }

            M30::I2c::I2cInputQueue::Message message{};
            message.type = M30::I2c::I2cInputQueue::Message::EType::PhysicalInput;
            message.physicalInput.id = id;
            message.physicalInput.pressed = inputs.GetState(id);
            if (SendMessage(&message))
            {
                dirty.ClearDirty();
            }
        }
    }
} // namespace M40::I2c
