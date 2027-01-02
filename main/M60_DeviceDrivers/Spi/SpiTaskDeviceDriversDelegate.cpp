// @file SpiTaskDeviceDriversDelegate.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiTaskDeviceDriversDelegate.hpp"
#include "../../M40_DomainModels/Spi/SpiInputQueueWriter.hpp"
#include "../../M40_DomainModels/Spi/SpiOutputQueueReader.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"

namespace M60::SpiService
{
    SpiTaskDeviceDriversDelegate::SpiTaskDeviceDriversDelegate(
        M40::SpiService::SpiOutputQueueReader& spiOutputQueueReader,
        M40::SpiService::SpiInputQueueWriter& spiInputQueueWriter,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    :
        TaskDeviceDriversDelegate(assert, log),
        _spiOutputQueueReader(spiOutputQueueReader),
        _spiInputQueueWriter(spiInputQueueWriter)
    {
        // No functionality required.
    }

    void SpiTaskDeviceDriversDelegate::Initialize() // NOSONAR: no const to be consequent
    {
        // No actions required.
    }

    void SpiTaskDeviceDriversDelegate::Run()
    {
        while (_spiOutputQueueReader.HasPendingResponse())
        {
            if (!_spiInputQueueWriter.SendResponse(
                    _spiOutputQueueReader.GetPendingResponse()))
            {
                // Keep the response pending so it is retried on the next run.
                break;
            }
            (void)_spiOutputQueueReader.PopPendingResponse();
        }
    }
}
