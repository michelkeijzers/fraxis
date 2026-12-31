// @file I2cInputQueueReader.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2cInputQueueReader.hpp"
#include "../../M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include "../../M90_Utilities/Time/ITimeUtilities.hpp"
#include "../ApplicationsManager.hpp"

namespace M20::Queues
{
    I2cInputQueueReader::I2cInputQueueReader(
        M90::Assert::IAssert& assert, M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M30::I2c::I2cInputQueue& i2cInputQueue,
        ApplicationsManager& applicationsManager,
        M90::Time::ITimeUtilities& timeUtilities)
    :
        M30::QueueProcessor(assert, log, stringUtilities),
        _applicationsManager(applicationsManager),
        _inputManager(applicationsManager),
        _timeUtilities(timeUtilities)
    {
        SetQueue(i2cInputQueue);
    }

    M30::I2c::I2cInputQueue& I2cInputQueueReader::GetI2cInputQueue()
    {
        return static_cast<M30::I2c::I2cInputQueue& >(GetQueue());
    }

    bool I2cInputQueueReader::HandleMessage()
    {
        bool handled = false;

        if (M30::I2c::I2cInputQueue::Message message{};
            GetI2cInputQueue().GetRtosQueue().Receive(&message, 0))
        {
            switch (message.type)
            {
            case M30::I2c::I2cInputQueue::Message::EType::JoystickDirection:
                _applicationsManager.OnJoystickDirectionChanged(
                    message.joystickDirection.id,
                    message.joystickDirection.direction);
                break;

            case M30::I2c::I2cInputQueue::Message::EType::JoystickButton:
                _applicationsManager.OnJoystickButtonChanged(
                    message.joystickButton.id, message.joystickButton.pressed);
                break;

            case M30::I2c::I2cInputQueue::Message::EType::PhysicalInput:
                _inputManager.HandlePhysicalInput(
                    message.physicalInput.id,
                    message.physicalInput.pressed,
                    _timeUtilities.GetCurrentTimeInUs());
                break;

            case M30::I2c::I2cInputQueue::Message::EType::SystemButton:
                _applicationsManager.OnSystemButtonChanged(message.systemButton.pressed);
                break;

            default:
                GetAssert().Fail(M30::Types::ETaskId::ApplicationsTask, "Unknown message type");
                break;
            }
            handled = true;
        }
        return handled;
    }

    bool I2cInputQueueReader::SetInputSettings(
        M30::Types::EInputId id,
        const M20::Inputs::InputSettings& settings)
    {
        return _inputManager.SetSettings(id, settings);
    }

    void I2cInputQueueReader::Update()
    {
        _inputManager.Update(_timeUtilities.GetCurrentTimeInUs());
    }
} // namespace M20::Queues
