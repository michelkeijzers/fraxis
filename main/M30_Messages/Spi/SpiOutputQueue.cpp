#include "SpiOutputQueue.hpp"
#include "../Queue.hpp"

SpiOutputQueue::SpiOutputQueue(
    M81::RtosQueue::IRtosQueue& rtosQueue)
:
    Queue(rtosQueue)
{
    // No functionality required
}
