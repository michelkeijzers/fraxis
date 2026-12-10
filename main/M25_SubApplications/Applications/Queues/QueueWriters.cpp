#include "QueueWriters.hpp"
#include "I2sOutputQueueWriter.hpp"
#include "LedStripsQueueWriter.hpp"
#include "SpiOutputQueueWriter.hpp"

QueueWriters::QueueWriters(
    I2sOutputQueueWriter& i2sOutputQueueWriter,
    LedStripsQueueWriter& ledStripsQueueWriter,
    SpiOutputQueueWriter& spiOutputQueueWriter)
:
    _i2sOutputQueueWriter(i2sOutputQueueWriter),
    _ledStripsQueueWriter(ledStripsQueueWriter),
    _spiOutputQueueWriter(spiOutputQueueWriter)
{
    // No functionality required.
}

I2sOutputQueueWriter& QueueWriters::GetI2sOutputQueueWriter()
{
    return _i2sOutputQueueWriter;
}

LedStripsQueueWriter& QueueWriters::GetLedStripsQueueWriter()
{
    return _ledStripsQueueWriter;
}

SpiOutputQueueWriter& QueueWriters::GetSpiOutputQueueWriter()
{
    return _spiOutputQueueWriter;
}
