// @file PassiveBuzzerQueueWriter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M40_DomainModels/PassiveBuzzer/PassiveBuzzerDomainModel.hpp"
#include "../../M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerDeviceDriver.hpp"
#include <array>
#include <cstdint>
#include <string>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M30::PassiveBuzzer
{
    class PassiveBuzzerQueue;
}

namespace M20
{
    class ApplicationsManager;
}

namespace M20::Queues
{
    class PassiveBuzzerQueueWriter : public M30::QueueProcessor
    {
    public:
        PassiveBuzzerQueueWriter(
            M90::Assert::IAssert& assert, 
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities,
            M30::PassiveBuzzer::PassiveBuzzerQueue& passiveBuzzerQueue,
            M20::ApplicationsManager& applicationsManager);

        PassiveBuzzerQueueWriter(
            const PassiveBuzzerQueueWriter& ) = delete;

        PassiveBuzzerQueueWriter& operator=(
            const PassiveBuzzerQueueWriter& ) = delete;

        PassiveBuzzerQueueWriter(
            PassiveBuzzerQueueWriter &&) = delete;

        PassiveBuzzerQueueWriter& operator=(
            PassiveBuzzerQueueWriter &&) = delete;

        ~PassiveBuzzerQueueWriter() override = default;

        void SendPlay(M30::Types::EPassiveBuzzerId passiveBuzzerId);

        void SendStop(M30::Types::EPassiveBuzzerId passiveBuzzerId);

        void SendFrequency(
            M30::Types::EPassiveBuzzerId passiveBuzzerId,
            uint32_t frequency);

        void SendDutyCycle(
            M30::Types::EPassiveBuzzerId passiveBuzzerId,
            uint8_t dutyCyclePercentage);

    private:
        M30::PassiveBuzzer::PassiveBuzzerQueue& GetPassiveBuzzerQueue();

        M20::ApplicationsManager& _applicationsManager;
    };
} // namespace M20::Queues
