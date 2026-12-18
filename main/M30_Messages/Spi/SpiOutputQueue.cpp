#include "SpiOutputQueue.hpp"
#include "../Queue.hpp"

namespace M30::Spi
{
    SpiOutputQueue::SpiOutputQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}
