#include "I2cInputQueueWriter.hpp"
#include "IoPins/IoPinsDomainModel.hpp"
#include "IoPins/IJoystick.hpp"
#include "IoPins/SystemButton.hpp"
#include "../../M30_Messages/I2c/I2cInputQueue.hpp"   
#include "../../M90_Utilities/Log/Log.hpp" 

namespace M40::I2c
{
    I2cInputQueueWriter::I2cInputQueueWriter(
        M90::Assert::IAssert &assert, M90::Log::ILog &log,
        M90::String::IStringUtilities &stringUtilities,
        I2cInputQueue &i2cInputQueue,
        IoPinsDomainModel &ioPins)
    :
        QueueProcessor(assert, log, stringUtilities), 
        
        _ioPins(ioPins)
    {
        SetQueue(i2cInputQueue);
    }

    I2cInputQueue &I2cInputQueueWriter::GetI2cInputQueue()
    {
        return static_cast<I2cInputQueue &>(GetQueue());
    }

    void I2cInputQueueWriter::SendMessages()
    {
        SendJoystickMessages(_ioPins.GetJoystick(Types::EJoystickId::Player1));
        SendJoystickMessages(_ioPins.GetJoystick(Types::EJoystickId::Player2));
        SendSystemButtonMessage(_ioPins.GetSystemButton());
    }

    void I2cInputQueueWriter::SendJoystickMessages(IJoystick &joystick)
    {
        if (joystick.GetButtonStateDirty().IsDirty())
        {
            I2cInputQueue::Message message{};
            message.type = I2cInputQueue::Message::EType::JoystickButton;
            message.joystickButton.id = joystick.GetId();
            message.joystickButton.pressed = joystick.GetButtonState();
            GetI2cInputQueue().GetRtosQueue().Send(&message, 0);
            joystick.GetButtonStateDirty().ClearDirty();
        }

        if (joystick.GetDirectionDirty().IsDirty())
        {
            I2cInputQueue::Message message{};
            message.type = I2cInputQueue::Message::EType::JoystickDirection;
            message.joystickDirection.id = joystick.GetId();
            message.joystickDirection.direction = joystick.GetDirection();
            GetI2cInputQueue().GetRtosQueue().Send(&message, 0);
            joystick.GetDirectionDirty().ClearDirty();
        }
    }

    void I2cInputQueueWriter::SendSystemButtonMessage(
        ISystemButton &systemButton)
    {
        M90::Dirty::Dirty &dirty = systemButton.GetStateDirty();
        if (dirty.IsDirty())
        {
            I2cInputQueue::Message message{};
            message.type = I2cInputQueue::Message::EType::SystemButton;
            message.systemButton.pressed = systemButton.GetState();
            GetI2cInputQueue().GetRtosQueue().Send(&message, 0);
            dirty.ClearDirty();
        }
    }
} // namespace M40::I2c
