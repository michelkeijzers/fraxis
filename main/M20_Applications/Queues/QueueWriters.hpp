// @file QueueWriters.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

namespace M20::Queues
{
    class I2cOutputQueueWriter;
    class LedStripsQueueWriter;
    class PassiveBuzzerQueueWriter;
    class SevenSegmentsDisplaysQueueWriter;
    class SpiOutputQueueWriter;

    class QueueWriters
    {
    public:
        QueueWriters(
            I2cOutputQueueWriter& i2cOutputQueueWriter,
            LedStripsQueueWriter& ledStripsQueueWriter,
            PassiveBuzzerQueueWriter& passiveBuzzerQueueWriter,
            SevenSegmentsDisplaysQueueWriter& sevenSegmentsDisplaysQueueWriter,
            SpiOutputQueueWriter& spiOutputQueueWriter);

        QueueWriters(const QueueWriters& ) = delete;

        QueueWriters& operator=(const QueueWriters& ) = delete;

        QueueWriters(QueueWriters &&) = delete;

        QueueWriters& operator=(QueueWriters &&) = delete;

        ~QueueWriters() = default;

        I2cOutputQueueWriter& GetI2cOutputQueueWriter();

        LedStripsQueueWriter& GetLedStripsQueueWriter();

        PassiveBuzzerQueueWriter& GetPassiveBuzzerQueueWriter();

        SevenSegmentsDisplaysQueueWriter& GetSevenSegmentsDisplaysQueueWriter();

        SpiOutputQueueWriter& GetSpiOutputQueueWriter();

    private:
        I2cOutputQueueWriter& _i2cOutputQueueWriter;

        LedStripsQueueWriter& _ledStripsQueueWriter;

        PassiveBuzzerQueueWriter& _passiveBuzzerQueueWriter;

        SevenSegmentsDisplaysQueueWriter& _sevenSegmentsDisplaysQueueWriter;

        SpiOutputQueueWriter& _spiOutputQueueWriter;
    };
} // namespace M20::Queues
