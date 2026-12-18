#include "LedStripsQueue.hpp"
#include "../Queue.hpp"

LedStripsQueue::LedStripsQueue(
    M81::RtosQueue::IRtosQueue& rtosQueue)
: 
    Queue(rtosQueue)
{
    // No functionality required.
}
