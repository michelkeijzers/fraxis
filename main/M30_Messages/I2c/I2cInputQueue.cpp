#include "I2cInputQueue.hpp"
#include "../Queue.hpp"

I2cInputQueue::I2cInputQueue(
    M81::RtosQueue::IRtosQueue& rtosQueue)
:
    Queue(rtosQueue)
{
    // No functionality required
}
