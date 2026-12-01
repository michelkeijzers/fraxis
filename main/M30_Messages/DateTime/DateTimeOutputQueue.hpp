#pragma once

#include "../Queue.hpp"
#include <cstdint>

namespace M30::DateTime
{
    class DateTimeOutputQueue : public Queue
    {
    public:
        DateTimeOutputQueue();
        ~DateTimeOutputQueue() override = default;

        struct Message
        {
            enum class EType : uint8_t
            {
                GetDateTime,
                SetDateTime,
                GetTemperature
            };

            EType type;

            union
            {
                struct
                {
                    uint16_t year;
                    uint8_t month;
                    uint8_t day;
                    uint8_t hour;
                    uint8_t minute;
                    uint8_t second;
                    uint8_t dayOfWeek;
                } dateTime;
            };
        };

        static constexpr uint32_t MESSAGE_QUEUE_LENGTH = 10;
        static constexpr uint32_t MESSAGE_QUEUE_ITEM_SIZE = sizeof(Message);
    };
}
