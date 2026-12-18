#include "Queue.hpp"

namespace M30
{
    Queue::Queue(
        M81::RtosQueue::IRtosQueue& rtosQueue)
    :   
        _rtosQueue(rtosQueue)
    {
        // No functionality required
    }

    M81::RtosQueue::IRtosQueue& Queue::GetRtosQueue() 
    {
        return _rtosQueue; 
    }
}
