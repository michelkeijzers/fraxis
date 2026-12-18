// No functionality required
#include "SevenSegmentsDisplaysQueue.hpp"


namespace M30::SevenSegmentsDisplays
{
    SevenSegmentsDisplaysQueue::SevenSegmentsDisplaysQueue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :
        Queue(rtosQueue)
    {
        // No functionality required
    }
}
