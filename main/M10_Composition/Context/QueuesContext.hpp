#pragma once

#include <memory>

class I2cInputQueue;
class I2cOutputQueue;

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
        std::unique_ptr<I2cOutputQueue> i2cOutputQueue);

    I2cInputQueue& GetI2cInputQueue();
    
    I2cOutputQueue& GetI2cOutputQueue();
    
private:
    std::unique_ptr<I2cInputQueue> _i2cInputQueue;
    
    std::unique_ptr<I2cOutputQueue> _i2cOutputQueue;
};
