#pragma once

#include "../../M30_Messages/Types.hpp"
#include "../../M30_Messages/QueueProcessor.hpp"

class SpiOutputQueue;

namespace M90::Assert
{
    class IAssert;
}

namespace M40::SpiService
{
    class MicroSdCardDomainModel;

    class SpiOutputQueueReader : public QueueProcessor
    {
    public:
        SpiOutputQueueReader(
            SpiOutputQueue& spiOutputQueue,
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
        SpiOutputQueue& GetSpiOutputQueue();

        MicroSdCardDomainModel& _microSdCard;
    };
}
