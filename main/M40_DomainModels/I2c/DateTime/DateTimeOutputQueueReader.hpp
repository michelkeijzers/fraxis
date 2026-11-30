#pragma once

#include "../../../M30_Messages/DateTime/DateTimeOutputQueue.hpp"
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
    class DateTimeOutputQueueReader : public DomainModel
    {
    public:
        DateTimeOutputQueueReader(
            M30::DateTime::DateTimeOutputQueue& dateTimeOutputQueue,
            M50::IDeviceModel& deviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        DateTimeOutputQueueReader(
            const DateTimeOutputQueueReader&) = delete;

        DateTimeOutputQueueReader& operator=(
            const DateTimeOutputQueueReader&) = delete;

        DateTimeOutputQueueReader(
            DateTimeOutputQueueReader&&) = delete;

        DateTimeOutputQueueReader& operator=(
            DateTimeOutputQueueReader&&) = delete;

        ~DateTimeOutputQueueReader() override = default;

        void ProcessNextMessage();

    private:
        M30::DateTime::DateTimeOutputQueue& _dateTimeOutputQueue;
    };
}
