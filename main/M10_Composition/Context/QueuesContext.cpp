#include "QueuesContext.hpp"
#include "../../M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../M81_RtosServices/RtosTask/RtosTask.hpp"

QueuesContext::QueuesContext()
:
    _i2cInputQueue(nullptr),
    _i2cOutputQueue(nullptr)
{
    // No functionality required.
}

QueuesContext::~QueuesContext() = default;

void QueuesContext::Set( // NOSONAR S107: >= 7 parameters
    std::unique_ptr<I2cInputQueue> i2cInputQueue,
    std::unique_ptr<I2cOutputQueue> i2cOutputQueue)
{
    _i2cInputQueue = std::move(i2cInputQueue);
    _i2cOutputQueue = std::move(i2cOutputQueue);
}

I2cInputQueue& QueuesContext::GetI2cInputQueue()
{
    return *_i2cInputQueue; 
}

I2cOutputQueue& QueuesContext::GetI2cOutputQueue() 
{
    return *_i2cOutputQueue; 
}
