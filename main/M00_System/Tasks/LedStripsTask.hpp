// @file LedStripsTask.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M40_DomainModels/LedStrips/LedStripsQueueReader.hpp"
#include "../../M60_DeviceDrivers/Ws28xx/Ws28xxTaskDeviceDriversDelegate.hpp"
#include "../../M90_Utilities/Task/Task.hpp"

namespace M60::Ws28xx
{
    class IWs28xxDeviceDriver;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class Ilog;
}

namespace M90::String
{
    class IStringUtilities;
}

class RtosTask;
class LedStrips;
namespace M30::LedStrips { class LedStripsQueue; }

namespace M00
{
    class WatchDog;
}

namespace M00::Tasks
{
    class LedStripsTask : public M90::Task::Task
    {
    public:
        explicit LedStripsTask(
            M40::LedStrips::LedStripsQueueReader& ledStripsQueueReader,
            M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate& ws28xxTaskDeviceDriversDelegate,
            M00::WatchDog& watchDog,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        LedStripsTask(
            const LedStripsTask&) = delete;
    
        LedStripsTask& operator=(
            const LedStripsTask&) = delete;
    
        LedStripsTask(
            LedStripsTask&&) = delete;
    
        LedStripsTask& operator=(
            LedStripsTask&&) = delete;

        ~LedStripsTask() override = default;
    
        void Initialize() override;

        void Run() override;
    
        static void TaskEntry(
            void* param);

    private:
        M40::LedStrips::LedStripsQueueReader& _ledStripsQueueReader;

        M60::Ws28xx::Ws28xxTaskDeviceDriversDelegate& _ws28xxTaskDeviceDriversDelegate;

        M00::WatchDog& _watchDog;
    };
}
