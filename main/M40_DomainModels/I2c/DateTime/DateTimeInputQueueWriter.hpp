#pragma once

#include "../../../M30_Messages/DateTime/DateTimeInputQueue.hpp"
#include "../../DomainModel.hpp"
#include <cstdint>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M40::I2c::DateTime
{
    class DateTimeInputQueueWriter : public DomainModel
    {
    public:
        DateTimeInputQueueWriter(
            M30::DateTime::DateTimeInputQueue& dateTimeInputQueue,
            M50::IDeviceModel& deviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        DateTimeInputQueueWriter(
            const DateTimeInputQueueWriter&) = delete;

        DateTimeInputQueueWriter& operator=(
            const DateTimeInputQueueWriter&) = delete;

        DateTimeInputQueueWriter(
            DateTimeInputQueueWriter&&) = delete;

        DateTimeInputQueueWriter& operator=(
            DateTimeInputQueueWriter&&) = delete;

        ~DateTimeInputQueueWriter() override = default;

    private:
        M30::DateTime::DateTimeInputQueue& _dateTimeInputQueue;
    };
}
