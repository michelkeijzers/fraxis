// @file I2cInputQueue.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../Types.hpp"
#include "../Queue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"

namespace M81::RtosQueue
{
    class IRtosQueue;
}

namespace M30::I2c
{
    class I2cInputQueue : public Queue
    {
    public:
        I2cInputQueue(
            M81::RtosQueue::IRtosQueue& rtosQueue);

        I2cInputQueue(
            const I2cInputQueue&) = delete;

        I2cInputQueue& operator=(
            const I2cInputQueue&) = delete;

        I2cInputQueue(
            I2cInputQueue&&) = delete;

        I2cInputQueue& operator=(
            I2cInputQueue&&) = delete;

        ~I2cInputQueue() override = default;

        struct Message
        {
            enum class EType : uint8_t
            {
                JoystickDirection,
                JoystickButton,
                SystemButton,
                PhysicalInput
            };

            EType type;
            union 
            {
                struct
                {
                    Types::EJoystickId id;
                    Types::EJoystickDirection direction;
                } joystickDirection;

                struct
                {
                    Types::EJoystickId id;
                    bool pressed;
                } joystickButton;

                struct
                {
                    bool pressed;
                } systemButton;

                struct
                {
                    Types::EInputId id;
                    bool pressed;
                } physicalInput;
            };
        };

        constexpr static uint32_t MESSAGE_QUEUE_LENGTH = 25;
    
        constexpr static uint32_t MESSAGE_QUEUE_ITEM_SIZE = sizeof(Message);
    };
}
