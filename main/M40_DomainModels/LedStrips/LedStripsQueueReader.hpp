// @file LedStripsQueueReader.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"

namespace M30::LedStrips { class LedStripsQueue; }

namespace M90::Log
{
    class ILog;
}

namespace M40::LedStrips
{
    class LedStripsDomainModel;

    class LedStripsQueueReader : public M30::QueueProcessor
    {
    public:
        LedStripsQueueReader(
            M30::LedStrips::LedStripsQueue& ledStripsQueue,
            LedStripsDomainModel& ledStrips,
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
        M30::LedStrips::LedStripsQueue& GetLedStripsQueue();
    
        LedStripsDomainModel& _ledStrips;
    };
}
