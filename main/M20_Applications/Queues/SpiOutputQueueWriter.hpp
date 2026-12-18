// @file SpiOutputQueueWriter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"
#include "../../M30_Messages/Types.hpp"
#include <cstdint>
#include <string>

namespace M30::Spi
{
    class SpiOutputQueue;
}

namespace M20
{
    class ApplicationsManager;
}

namespace M20::Queues
{
    class SpiOutputQueueWriter : public M30::QueueProcessor
    {
    public:
        SpiOutputQueueWriter(M90::Assert::IAssert& assert, M90::Log::ILog& log,
                             M90::String::IStringUtilities& stringUtilities,
                             M30::Spi::SpiOutputQueue& spiOutputQueue,
                             M20::ApplicationsManager& applicationsManager);

        SpiOutputQueueWriter(const SpiOutputQueueWriter& ) = delete;

        SpiOutputQueueWriter& operator=(const SpiOutputQueueWriter& ) = delete;

        SpiOutputQueueWriter(SpiOutputQueueWriter &&) = delete;

        SpiOutputQueueWriter& operator=(SpiOutputQueueWriter &&) = delete;

        ~SpiOutputQueueWriter() override = default;

        // void SendReadFile( // NOSONAR VCR001: TODO SPI
        //     std::string fileName);

        // void SendSaveFile( // NOSONAR VCR001: TODO SPI
        //     std::string fileName);

    private:
        M30::Spi::SpiOutputQueue& GetSpiOutputQueue();

        M20::ApplicationsManager& _applicationsManager;
    };
} // namespace M20::Queues
