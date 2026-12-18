#include "I2cInputQueue.hpp"
#include "../Queue.hpp"

namespace M30::I2c
{
    I2cInputQueue::I2cInputQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}
