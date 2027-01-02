// @file PassiveBuzzerTaskDeviceDriversDelegate.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../TaskDeviceDriversDelegate.hpp"

#include <cstdint>

namespace M40::PassiveBuzzer
{
    class PassiveBuzzerDomainModel;
}

namespace M50::PassiveBuzzer
{
    class IPassiveBuzzerDeviceModel;
}

namespace M60::PassiveBuzzer
{
    class IPassiveBuzzerDeviceDriver;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M60::PassiveBuzzer
{
    class PassiveBuzzerTaskDeviceDriversDelegate : public TaskDeviceDriversDelegate
    {
    public:
        PassiveBuzzerTaskDeviceDriversDelegate(
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M40::PassiveBuzzer::PassiveBuzzerDomainModel& domainModel,
            M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& deviceModel,
            M60::PassiveBuzzer::IPassiveBuzzerDeviceDriver& deviceDriver);

        PassiveBuzzerTaskDeviceDriversDelegate(
            const PassiveBuzzerTaskDeviceDriversDelegate&) = delete;

        PassiveBuzzerTaskDeviceDriversDelegate& operator=(
            const PassiveBuzzerTaskDeviceDriversDelegate&) = delete;
        
        PassiveBuzzerTaskDeviceDriversDelegate(
            PassiveBuzzerTaskDeviceDriversDelegate&&) = delete;
        
        PassiveBuzzerTaskDeviceDriversDelegate& operator=(
            PassiveBuzzerTaskDeviceDriversDelegate&&) = delete;

        ~PassiveBuzzerTaskDeviceDriversDelegate() override = default;

        void Initialize();

        void Run();

    private:
        M40::PassiveBuzzer::PassiveBuzzerDomainModel& _domainModel;

        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& _deviceModel;

        M60::PassiveBuzzer::IPassiveBuzzerDeviceDriver& _deviceDriver;
    };
}
