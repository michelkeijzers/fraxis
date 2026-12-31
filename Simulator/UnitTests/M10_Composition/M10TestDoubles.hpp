// @file M10TestDoubles.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only
//
// Shared test environment for the M10 composition unit tests.

#pragma once

#include "../M00_System/M00TestDoubles.hpp"
#include "../M90_Utilities/TestDoubles.hpp"
#include "../../../main/M00_System/DiagnosticsManager.hpp"
#include "../../../main/M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "../../../main/M00_System/WatchDog.hpp"
#include "../../../main/M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../../main/M80_Services/GpioService/WindowsGpioService.hpp"
#include "../../../main/M80_Services/I2cService/WindowsI2cService.hpp"
#include "../../../main/M80_Services/NvsService/WindowsNvsService.hpp"
#include "../../../main/M80_Services/RandomService/WindowsRandomService.hpp"
#include "../../../main/M80_Services/RmtService/WindowsRmtService.hpp"
#include "../../../main/M80_Services/SpiService/WindowsSpiService.hpp"
#include "../../../main/M81_RtosServices/RtosQueue/WindowsRtosQueue.hpp"
#include "../../../main/M90_Utilities/Algorithm/Algorithm.hpp"
#include "../../../main/M90_Utilities/Container/ContainerUtilities.hpp"
#include "../../../main/M90_Utilities/Math/MathUtilities.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../main/M90_Utilities/Time/TimeUtilities.hpp"
#include <cstdint>

namespace M10::UnitTests
{
    /// @brief Holds the shared dependencies needed to build M10 context objects.
    /// @remarks Members are declared in dependency order so all references stay
    /// valid during construction and destruction.
    struct TestEnvironment
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M90::Time::TimeUtilities timeUtilities;
        M90::Algorithm::Algorithm algorithm;
        M90::Container::ContainerUtilities containerUtilities;
        M90::Math::MathUtilities mathUtilities;

        M81::RtosQueue::WindowsRtosQueue rtosQueue{
            assertion, 8, sizeof(uint32_t) };
        M30::Diagnostics::DiagnosticsQueue diagnosticsQueue{ rtosQueue };
        M00::UnitTests::RecordingUartService uart;
        M00::DiagnosticsManager diagnosticsManager{
            assertion, stringUtilities, uart };
        M00::Queues::DiagnosticsQueueWriter diagnosticsQueueWriter{
            diagnosticsQueue, assertion, log, stringUtilities };
        M00::WatchDog watchDog{
            diagnosticsManager, diagnosticsQueueWriter, timeUtilities,
            assertion };

        M80::GpioService::WindowsGpioService gpio{ assertion };
        M80::I2cService::WindowsI2cService i2c{ assertion };
        M80::SpiService::WindowsSpiService spi{ assertion };
        M80::RmtService::WindowsRmtService rmt{ assertion };
        M80::RandomService::WindowsRandomService random{ assertion };
        M80::NvsService::WindowsNvsService nvs{ assertion };
    };
}
