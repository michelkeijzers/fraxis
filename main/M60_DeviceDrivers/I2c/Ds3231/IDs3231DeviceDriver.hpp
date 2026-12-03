#pragma once

#include "../../../M30_Messages/Types.hpp"
#include <cstdint>

namespace M81::RtosTask
{
    class IRtosTask;
}

namespace M60::I2c
{
    class IDs3231DeviceDriver
    {
    public:
        virtual ~IDs3231DeviceDriver() = default;

        virtual const Types::DateTimeStamp GetDateTime() = 0;

        virtual void SetDateTime(
            const Types::DateTimeStamp dateTime) = 0;

        virtual void SetRtosTask(
            M81::RtosTask::IRtosTask& rtosTask) = 0;

        virtual float GetTemperature() = 0;
    };
}
