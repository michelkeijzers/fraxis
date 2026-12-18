#include "I2cOutputQueue.hpp"
#include "../Queue.hpp"

namespace M30::I2c
{
    I2cOutputQueue::I2cOutputQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}
