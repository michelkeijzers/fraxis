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
    M30::Spi::SpiOutputQueue& spiOutputQueue, 
    ApplicationsManager& applicationsManager) 
:   
    M30::QueueProcessor(assert, log, stringUtilities),
    _applicationsManager(applicationsManager)
{
    SetQueue(spiOutputQueue);
}

M30::Spi::SpiOutputQueue& SpiOutputQueueWriter::GetSpiOutputQueue() 
{
    return static_cast<M30::Spi::SpiOutputQueue&>(GetQueue()); 
}

// NOSONAR TODO SPI
// void I2cOutputQueueWriter::SendLed(
//     M30::Types::ELedId ledId, 
//     bool state)
// {
//     M30::I2c::I2cOutputQueue::Message message;
//     message.type = M30::I2c::I2cOutputQueue::Message::EType::Led;
//     message.led.id = ledId;
//     message.led.state = state;
//     GetI2cOutputQueue().GetRtosQueue().Send(&message, 0);
// }
