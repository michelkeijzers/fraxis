// @file SpiOutputQueueReader.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiOutputQueueReader.hpp"
#include "MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Log/ILog.hpp"

namespace M40::SpiService
{
    SpiOutputQueueReader::SpiOutputQueueReader(
        M30::Spi::SpiOutputQueue& spiOutputQueue,
        MicroSdCardDomainModel& microSdCard,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :  
        M30::QueueProcessor(assert, log, stringUtilities),
        _microSdCard(microSdCard)
    {
        SetQueue(spiOutputQueue);
    }

    M30::Spi::SpiOutputQueue& SpiOutputQueueReader::GetSpiOutputQueue()
    {
        return static_cast<M30::Spi::SpiOutputQueue&>(GetQueue());
    }

    bool SpiOutputQueueReader::HandleMessage() 
    {
        bool handled = false;

        M30::Spi::SpiOutputQueue::Message message = {};
        auto& queue = GetSpiOutputQueue();
        if (auto& rtosQueue = queue.GetRtosQueue(); rtosQueue.Receive(&message, 0))
        {
            switch (message.type) // NOSONAR S1301: only one case (yet)
            {
            case M30::Spi::SpiOutputQueue::Message::EType::MicroSdCardWrite:
            {
                size_t bytesWritten = 0;
                const bool written = _microSdCard.WriteFile(
                    message.microSdCardWrite.data.data(),
                    message.microSdCardWrite.length,
                    &bytesWritten);
                if (!written)
                {
                    GetLog().Text(
                        M30::Types::ETaskId::SpiTask,
                        "Failed to write to microSD card",
                        M30::Types::ELogLevel::Error);
                }
                break;
            }

            default:
                GetAssert().Fail(M30::Types::ETaskId::SpiTask, "Unknown message type");
                break;
            }
            handled = true;
        }
        return handled;
    }
}
