#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"

class LedStripsQueue;

namespace M90::Log
{
    class ILog;
}

namespace M40::LedStrips
{
    class LedStrips;

    class LedStripsQueueReader : public QueueProcessor
    {
    public:
        LedStripsQueueReader(
            LedStripsQueue& ledStripsQueue,
            LedStrips& ledStrips,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        LedStripsQueueReader(
            const LedStripsQueueReader&) = delete;
    
        LedStripsQueueReader& operator=(
            const LedStripsQueueReader&) = delete;
    
        LedStripsQueueReader(
            LedStripsQueueReader&&) = delete;
    
        LedStripsQueueReader& operator=(
            LedStripsQueueReader&&) = delete;

        ~LedStripsQueueReader() override = default;
    
        bool HandleMessage();

    private:
        LedStripsQueue& GetLedStripsQueue();
    
        LedStrips& _ledStrips;
    };
}
