#include "SpiOutputQueueWriter.hpp"
#include "../ApplicationsManager.hpp"
#include "../../M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModel.hpp"
#include "../../M90_Utilities/String/StringUtilities.hpp"

SpiOutputQueueWriter::SpiOutputQueueWriter(
    M90::Assert::IAssert &assert,
    M90::Log::ILog& log,
    M90::String::IStringUtilities& stringUtilities,
    SpiOutputQueue& spiOutputQueue, 
    ApplicationsManager& applicationsManager) 
:   
    QueueProcessor(assert, log, stringUtilities),
    _applicationsManager(applicationsManager)
{
    SetQueue(spiOutputQueue);
}

SpiOutputQueue& SpiOutputQueueWriter::GetSpiOutputQueue() 
{
    return static_cast<SpiOutputQueue&>(GetQueue()); 
}

// NOSONAR TODO SPI
// void I2cOutputQueueWriter::SendLed(
//     Types::ELedId ledId, 
//     bool state)
// {
//     I2cOutputQueue::Message message;
//     message.type = I2cOutputQueue::Message::EType::Led;
//     message.led.id = ledId;
//     message.led.state = state;
//     GetI2cOutputQueue().GetRtosQueue().Send(&message, 0);
// }
