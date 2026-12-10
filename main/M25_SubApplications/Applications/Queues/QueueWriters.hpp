#pragma once

// TODO What about DiagnosticsQueueWriter? (does not exist)

class I2sOutputQueueWriter;
class LedStripsQueueWriter;
class SpiOutputQueueWriter;

class QueueWriters
{
public:
    QueueWriters(
        I2sOutputQueueWriter& i2sOutputQueueWriter,
        LedStripsQueueWriter& ledStripsQueueWriter,
        SpiOutputQueueWriter& spiOutputQueueWriter);

    QueueWriters(
        const QueueWriters&) = delete;

    QueueWriters& operator=(
        const QueueWriters&) = delete;

    QueueWriters(
        QueueWriters&&) = delete;

    QueueWriters& operator=(
        QueueWriters&&) = delete;

    ~QueueWriters() = default;

    I2sOutputQueueWriter& GetI2sOutputQueueWriter();

    LedStripsQueueWriter& GetLedStripsQueueWriter();

    SpiOutputQueueWriter& GetSpiOutputQueueWriter();


private:
    I2sOutputQueueWriter& _i2sOutputQueueWriter;
    
    LedStripsQueueWriter& _ledStripsQueueWriter;

    SpiOutputQueueWriter& _spiOutputQueueWriter;
};
