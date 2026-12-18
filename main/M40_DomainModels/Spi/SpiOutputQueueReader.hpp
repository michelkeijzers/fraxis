// @file SpiOutputQueueReader.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/Types.hpp"
#include "../../M30_Messages/QueueProcessor.hpp"

namespace M30::Spi { class SpiOutputQueue; }

namespace M90::Assert
{
    class IAssert;
}

namespace M40::SpiService
{
    class MicroSdCardDomainModel;

    class SpiOutputQueueReader : public M30::QueueProcessor
    {
    public:
        SpiOutputQueueReader(
            M30::Spi::SpiOutputQueue& spiOutputQueue,
            MicroSdCardDomainModel& microSdCard,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        SpiOutputQueueReader(
            const SpiOutputQueueReader&) = delete;
    
        SpiOutputQueueReader& operator=(
            const SpiOutputQueueReader&) = delete;
    
        SpiOutputQueueReader(
            SpiOutputQueueReader&&) = delete;
    
        SpiOutputQueueReader& operator=(
            SpiOutputQueueReader&&) = delete;

        ~SpiOutputQueueReader() override = default;
    
        bool HandleMessage();

    private:
        M30::Spi::SpiOutputQueue& GetSpiOutputQueue();

        MicroSdCardDomainModel& _microSdCard;
    };
}
