#include "I2cOutputQueue.hpp"
#include "../Queue.hpp"

I2cOutputQueue::I2cOutputQueue(
    M81::RtosQueue::IRtosQueue& rtosQueue)
:
    Queue(rtosQueue)
{
    // No functionality required
}
