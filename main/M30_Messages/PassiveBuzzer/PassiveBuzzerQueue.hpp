// @file PassiveBuzzerQueue.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/Queue.hpp"
#include "../../M30_Messages/Types.hpp"
#include <cstdint>
// Do not remove cstddef, needed for size_t in ESP build.
#include <cstddef>

namespace M81::RtosQueue
{
    class IRtosQueue;
};

namespace M30::PassiveBuzzer
{
    class PassiveBuzzerQueue : public Queue
    {
    public:
        PassiveBuzzerQueue(
            M81::RtosQueue::IRtosQueue& rtosQueue);

        ~PassiveBuzzerQueue() override = default;

        struct Message
        {
            enum class EType : uint8_t
            {
                Play,
                Stop,
                SetFrequency,
                SetDutyCycle
            };

            EType type;

            union
            {
                struct
                {
                    Types::EPassiveBuzzerId passiveBuzzerId;
                } play;

                struct
                {
                    Types::EPassiveBuzzerId passiveBuzzerId;
                } stop;

                struct
                {
                    Types::EPassiveBuzzerId passiveBuzzerId;
                    uint32_t frequency;
                } setFrequency;

                struct
                {
                    Types::EPassiveBuzzerId passiveBuzzerId;
                    uint8_t dutyCyclePercentage;
                } setDutyCycle;
            };
        };

        constexpr static uint32_t MESSAGE_QUEUE_LENGTH = 10;

        constexpr static uint32_t MESSAGE_QUEUE_ITEM_SIZE = sizeof(Message);
    };
}
