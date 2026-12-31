// @file SpiTaskDeviceDriversDelegate.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../TaskDeviceDriversDelegate.hpp"

namespace M40::SpiService
{
    class SpiInputQueueWriter;
    class SpiOutputQueueReader;
}

namespace M60::SpiService
{
    class SpiTaskDeviceDriversDelegate;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M60::SpiService
{
    class SpiTaskDeviceDriversDelegate : public TaskDeviceDriversDelegate
    {
    public:
        SpiTaskDeviceDriversDelegate(
            M40::SpiService::SpiOutputQueueReader& spiOutputQueueReader,
            M40::SpiService::SpiInputQueueWriter& spiInputQueueWriter,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        SpiTaskDeviceDriversDelegate(
            const SpiTaskDeviceDriversDelegate&) = delete;
        
        SpiTaskDeviceDriversDelegate& operator=(
            const SpiTaskDeviceDriversDelegate&) = delete;
        
        SpiTaskDeviceDriversDelegate(
            SpiTaskDeviceDriversDelegate&&) = delete;
        
        SpiTaskDeviceDriversDelegate& operator=(
            SpiTaskDeviceDriversDelegate&&) = delete;

        ~SpiTaskDeviceDriversDelegate() = default;

        void Initialize();

        void Run();

    private:
        M40::SpiService::SpiOutputQueueReader& _spiOutputQueueReader;

        M40::SpiService::SpiInputQueueWriter& _spiInputQueueWriter;
    };
}
