#include "DiagnosticsQueue.hpp"
#include "../Queue.hpp"

namespace M30::Diagnostics
{
    DiagnosticsQueue::DiagnosticsQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}
