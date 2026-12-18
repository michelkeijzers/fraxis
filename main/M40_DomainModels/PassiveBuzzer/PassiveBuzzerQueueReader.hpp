// @file PassiveBuzzerQueueReader.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M00_System/Tasks/PassiveBuzzerTask.hpp"
#include "../../M30_Messages/QueueProcessor.hpp"
#include "../../M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.hpp"
#include "../../M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerTaskDeviceDriversDelegate.hpp"
#include "../PassiveBuzzer/PassiveBuzzerDomainModel.hpp"

namespace M30::PassiveBuzzer { class PassiveBuzzerQueue; }

namespace M40::PassiveBuzzer
{
    class PassiveBuzzerQueueReader : public M30::QueueProcessor
    {
    public:
        PassiveBuzzerQueueReader(
            M30::PassiveBuzzer::PassiveBuzzerQueue& passiveBuzzerQueue,
            PassiveBuzzerDomainModel& passiveBuzzer,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        PassiveBuzzerQueueReader(
            const PassiveBuzzerQueueReader&) = delete;
    
        PassiveBuzzerQueueReader& operator=(
            const PassiveBuzzerQueueReader&) = delete;
    
        PassiveBuzzerQueueReader(
            PassiveBuzzerQueueReader&&) = delete;
    
        PassiveBuzzerQueueReader& operator=(
            PassiveBuzzerQueueReader&&) = delete;

        ~PassiveBuzzerQueueReader() override = default;

        bool HandleMessage();

    private:
        M30::PassiveBuzzer::PassiveBuzzerQueue& GetPassiveBuzzerQueue();

        PassiveBuzzerDomainModel& _passiveBuzzer;
    };
}
