// @file DiagnosticsTaskBuilder.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M00_System/WatchDog.hpp"

namespace M10::Diagnostics
{
    class DiagnosticsContext;
}
namespace M30::Diagnostics
{
    class DiagnosticsQueue;
}

namespace M81::RtosService
{
    class IRtosService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M80::UartService
{
    class IUartService;
}

namespace M80::NvsService
{
class INvsService;
}

namespace M10::Diagnostics
{
    class DiagnosticsTaskBuilder
    {
    public:
        DiagnosticsTaskBuilder() = default;

        void Build(M81::RtosService::IRtosService &rtosService,
                   DiagnosticsContext &context, M90::Assert::IAssert &assert,
                   M90::Log::ILog &log,
                   M90::String::IStringUtilities &stringUtilities,
                   M90::Time::ITimeUtilities &timeUtilities,
                   M80::UartService::IUartService &uart,
                   M80::NvsService::INvsService &nvsService,
                   M00::WatchDog::RecoveryAction recoveryAction,
                   M00::WatchDog::RestartAction restartAction = nullptr);

      private:
        void CreateTask(DiagnosticsContext &context,
                        M81::RtosService::IRtosService &rtosService,
                        M90::Time::ITimeUtilities &timeUtilities,
                        M90::Assert::IAssert &assert, M90::Log::ILog &log,
                        M80::UartService::IUartService &uart,
                        M80::NvsService::INvsService &nvsService);
    };
} // namespace M10::Diagnostics
