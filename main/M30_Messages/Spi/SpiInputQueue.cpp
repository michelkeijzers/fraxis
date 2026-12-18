#include "SpiInputQueue.hpp"
#include "../Queue.hpp"

namespace M30::Spi
{
    SpiInputQueue::SpiInputQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}
