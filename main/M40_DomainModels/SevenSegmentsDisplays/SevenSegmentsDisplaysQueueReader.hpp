// @file SevenSegmentsDisplaysQueueReader.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Tm1637DomainModelArray.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M30_Messages/QueueProcessor.hpp"
#include <array> 

namespace M30::SevenSegmentsDisplays { class SevenSegmentsDisplaysQueue; }

namespace M40::SevenSegmentsDisplays
{
    class Tm1637DomainModel;

    class SevenSegmentsDisplaysQueueReader : public M30::QueueProcessor
    {
    public:
        SevenSegmentsDisplaysQueueReader(
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue& sevenSegmentsDisplaysQueue,
            Tm1637DomainModelArray& tm1637Array,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        SevenSegmentsDisplaysQueueReader(
            const SevenSegmentsDisplaysQueueReader&) = delete;
    
        SevenSegmentsDisplaysQueueReader& operator=(
            const SevenSegmentsDisplaysQueueReader&) = delete;
    
        SevenSegmentsDisplaysQueueReader(
            SevenSegmentsDisplaysQueueReader&&) = delete;
    
        SevenSegmentsDisplaysQueueReader& operator=(
            SevenSegmentsDisplaysQueueReader&&) = delete;

        ~SevenSegmentsDisplaysQueueReader() override = default;
    
        bool HandleMessage();

    private:
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue& GetSevenSegmentsDisplaysQueue();
    
        Tm1637DomainModel& GetTm1637ById(
            M30::Types::ETm1637Id tm1637Id);

        M40::SevenSegmentsDisplays::Tm1637DomainModelArray& _tm1637Array;
    };
}
