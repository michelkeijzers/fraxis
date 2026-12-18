// No functionality required

#include "PassiveBuzzerQueue.hpp"

namespace M30::PassiveBuzzer
{
    PassiveBuzzerQueue::PassiveBuzzerQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}
