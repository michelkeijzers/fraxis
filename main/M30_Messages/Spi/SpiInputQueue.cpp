#include "SpiInputQueue.hpp"
#include "../Queue.hpp"

SpiInputQueue::SpiInputQueue(
    M81::RtosQueue::IRtosQueue& rtosQueue)
:
    Queue(rtosQueue)
{
    // No functionality required
}
