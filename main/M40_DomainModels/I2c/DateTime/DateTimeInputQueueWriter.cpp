#include "DateTimeInputQueueWriter.hpp"
#include "../../../M30_Messages/DateTime/DateTimeInputQueue.hpp"

namespace M40::I2c::DateTime
{
    DateTimeInputQueueWriter::DateTimeInputQueueWriter(
        M30::DateTime::DateTimeInputQueue& dateTimeInputQueue,
        M50::IDeviceModel& deviceModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    : 
        DomainModel(deviceModel, assert, log),
        _dateTimeInputQueue(dateTimeInputQueue)
    {
        //  No functionality required.
    }
}
