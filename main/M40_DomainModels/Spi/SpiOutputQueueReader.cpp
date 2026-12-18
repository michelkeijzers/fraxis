#include "SpiOutputQueueReader.hpp"
#include "MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"

namespace M40::SpiService
{
    SpiOutputQueueReader::SpiOutputQueueReader(
        SpiOutputQueue& spiOutputQueue,
        MicroSdCardDomainModel& microSdCard,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :  
        QueueProcessor(assert, log, stringUtilities),
        _microSdCard(microSdCard)
    {
        SetQueue(spiOutputQueue);
    }

    SpiOutputQueue& SpiOutputQueueReader::GetSpiOutputQueue()
    {
        return static_cast<SpiOutputQueue&>(GetQueue());
    }

    bool SpiOutputQueueReader::HandleMessage() 
    {
        bool handled = false;

        SpiOutputQueue::Message message = {};
        auto& queue = GetSpiOutputQueue();
        if (auto& rtosQueue = queue.GetRtosQueue(); rtosQueue.Receive(&message, 0))
        {
            switch (message.type) // NOSONAR S1301: only one case (yet)
            {
            case SpiOutputQueue::Message::EType::MicroSdCardWrite:
                //_microSdCard.Write(); // NOSONAR TODO SPI
                break;

            default:
                GetAssert().Fail(Types::ETaskId::SpiTask, "Unknown message type");
                break;
            }
            handled = true;
        }
        return handled;
    }
}
