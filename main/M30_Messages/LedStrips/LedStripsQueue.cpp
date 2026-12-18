#include "LedStripsQueue.hpp"
#include "../Queue.hpp"

namespace M30::LedStrips
{
    LedStripsQueue::LedStripsQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    : 
        Queue(rtosQueue)
    {
        // No functionality required.
    }
}
