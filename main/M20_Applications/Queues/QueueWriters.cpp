// @file QueueWriters.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "QueueWriters.hpp"
#include "I2cOutputQueueWriter.hpp"
#include "LedStripsQueueWriter.hpp"
#include "PassiveBuzzerQueueWriter.hpp"
#include "SevenSegmentsDisplaysQueueWriter.hpp"
#include "SpiOutputQueueWriter.hpp"

namespace M20::Queues
{
    QueueWriters::QueueWriters(
        I2cOutputQueueWriter& i2cOutputQueueWriter,
        LedStripsQueueWriter& ledStripsQueueWriter,
        PassiveBuzzerQueueWriter& passiveBuzzerQueueWriter,
        SevenSegmentsDisplaysQueueWriter& sevenSegmentsDisplaysQueueWriter,
        SpiOutputQueueWriter& spiOutputQueueWriter)
        : _i2cOutputQueueWriter(i2cOutputQueueWriter),
          _ledStripsQueueWriter(ledStripsQueueWriter),
          _passiveBuzzerQueueWriter(passiveBuzzerQueueWriter),
          _sevenSegmentsDisplaysQueueWriter(sevenSegmentsDisplaysQueueWriter),
          _spiOutputQueueWriter(spiOutputQueueWriter)
    {
        // No functionality required.
    }

    I2cOutputQueueWriter& QueueWriters::GetI2cOutputQueueWriter()
    {
        return _i2cOutputQueueWriter;
    }

    LedStripsQueueWriter& QueueWriters::GetLedStripsQueueWriter()
    {
        return _ledStripsQueueWriter;
    }

    PassiveBuzzerQueueWriter& QueueWriters::GetPassiveBuzzerQueueWriter()
    {
        return _passiveBuzzerQueueWriter;
    }

    SevenSegmentsDisplaysQueueWriter& 
    QueueWriters::GetSevenSegmentsDisplaysQueueWriter()
    {
        return _sevenSegmentsDisplaysQueueWriter;
    }

    SpiOutputQueueWriter& QueueWriters::GetSpiOutputQueueWriter()
    {
        return _spiOutputQueueWriter;
    }
} // namespace M20::Queues
