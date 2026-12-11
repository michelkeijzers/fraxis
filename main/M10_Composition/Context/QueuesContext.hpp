#pragma once

#include <memory>

class I2cInputQueue;
class I2cOutputQueue;

namespace M30::DateTime
{
    class DateTimeInputQueue;
    class DateTimeOutputQueue;
}

class QueuesContext
{
public:
    QueuesContext();

    QueuesContext(
        const QueuesContext&) = delete;

    QueuesContext& operator=(
        const QueuesContext&) = delete;

    QueuesContext(
        QueuesContext&&) = delete;

    QueuesContext& operator=(
        QueuesContext&&) = delete;

    ~QueuesContext();

    void Set(
        std::unique_ptr<I2cInputQueue> i2cInputQueue,
        std::unique_ptr<I2cOutputQueue> i2cOutputQueue,
        std::unique_ptr<M30::DateTime::DateTimeInputQueue> dateTimeInputQueue,
        std::unique_ptr<M30::DateTime::DateTimeOutputQueue> dateTimeOutputQueue);

    I2cInputQueue& GetI2cInputQueue();
    
    I2cOutputQueue& GetI2cOutputQueue();
    
    M30::DateTime::DateTimeInputQueue& GetDateTimeInputQueue();

    M30::DateTime::DateTimeOutputQueue& GetDateTimeOutputQueue();

private:
    std::unique_ptr<I2cInputQueue> _i2cInputQueue;
    
    std::unique_ptr<I2cOutputQueue> _i2cOutputQueue;

    std::unique_ptr<M30::DateTime::DateTimeInputQueue> _dateTimeInputQueue;

    std::unique_ptr<M30::DateTime::DateTimeOutputQueue> _dateTimeOutputQueue;
};
