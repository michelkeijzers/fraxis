#include "DiagnosticsQueue.hpp"
#include "../Queue.hpp"

DiagnosticsQueue::DiagnosticsQueue(
    M81::RtosQueue::IRtosQueue& rtosQueue)
:
    Queue(rtosQueue)
{
    // No functionality required
}