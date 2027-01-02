// @file Builder.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Builder.hpp"
#include "../M00_System/BuildFlags.hpp"
#include "../M00_System/DeviceSettings.hpp"
#include "../M00_System/Tasks/I2cTask.hpp"
#include "../M20_Applications/ApplicationsTask.hpp"
#include "../M30_Messages/I2c/I2cInputQueue.hpp"
#include "../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../M40_DomainModels/I2c/DateTime/DateTimeDomainModel.hpp"
#include "../M40_DomainModels/I2c/I2cInputQueueWriter.hpp"
#include "../M40_DomainModels/I2c/I2cOutputQueueReader.hpp"
#include "../M40_DomainModels/I2c/IoPins/IoPinsDomainModel.hpp"
#include "../M40_DomainModels/I2c/IoPins/Joystick.hpp"
#include "../M40_DomainModels/I2c/IoPins/Led.hpp"
#include "../M40_DomainModels/I2c/IoPins/SystemButton.hpp"
#include "../M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.hpp"
#include "../M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.hpp"
#include "../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.hpp"
#include "../M60_DeviceDrivers/Ws28xx/Ws2812Rmt.hpp"
#include "../M80_Services/I2cService/II2cService.hpp"
#include "../M81_RtosServices/RtosService/RtosService.hpp"
#include "../M81_RtosServices/RtosTask/RtosTask.hpp"
#include "../M90_Utilities/Algorithm/Algorithm.hpp"
#include "../M90_Utilities/Assert/Assert.hpp"
#include "../M90_Utilities/Container/ContainerUtilities.hpp"
#include "../M90_Utilities/Log/Log.hpp"
#include "../M90_Utilities/Math/MathUtilities.hpp"
#include "../M90_Utilities/String/StringUtilities.hpp"
#include "../M90_Utilities/Time/TimeUtilities.hpp"
#include "Applications/ApplicationsTaskBuilder.hpp"
#include "Diagnostics/DiagnosticsTaskBuilder.hpp"
#include "I2c/I2cTaskBuilder.hpp"
#include "LedStrips/LedStripsTaskBuilder.hpp"
#include "PassiveBuzzer/PassiveBuzzerTaskBuilder.hpp"
#include "SevenSegmentsDisplays/SevenSegmentsDisplaysTaskBuilder.hpp"
#include "Spi/SpiTaskBuilder.hpp"
#ifdef ESP_PLATFORM
#include "esp_system.h"
#else
#include <cstdlib>
#endif
#include <memory>

namespace
{
void RestartTimedOutTask(M30::Types::ETaskId taskId)
{
    (void)taskId;
#ifdef ESP_PLATFORM
        // Restart the device so a stuck task cannot block the system.
        esp_restart();
#else
        // Stop the simulator, as an assert does, so a stuck task cannot
        // block it.
        std::abort();
#endif
}
}

namespace M80::RandomService
{
    class IRandomService;
}

namespace M90
{
    namespace Algorithm
    {
        class IAlgorithm;
    }

    namespace Assert
    {
        class IAssert;
    }

    namespace Container
    {
        class IContainerUtilities;
    }

    namespace Log
    {
        class ILog;
    }

    namespace String
    {
        class IStringUtilities;
    }
} // namespace M90

namespace M10
{
    using Applications::ApplicationsTaskBuilder;
    using Diagnostics::DiagnosticsTaskBuilder;
    using I2c::I2cTaskBuilder;
    using LedStrips::LedStripsTaskBuilder;
    using PassiveBuzzer::PassiveBuzzerTaskBuilder;
    using SevenSegmentsDisplays::SevenSegmentsDisplaysTaskBuilder;
    using Spi::SpiTaskBuilder;

    Builder::Builder() : _context(nullptr) {}

    Context& Builder::GetContext()
    {
        return *_context;
    }

    M00::WatchDog::RecoveryAction Builder::GetWatchDogRecoveryAction()
    {
        return [this](M30::Types::ETaskId taskId)
        { RecoverTimedOutTask(taskId); };
    }

    M00::WatchDog::RestartAction Builder::GetWatchDogRestartAction() const
    {
        return RestartTimedOutTask;
    }

    void Builder::RecoverTimedOutTask(M30::Types::ETaskId taskId)
    {
        using enum M30::Types::ETaskId;
        switch (taskId)
        {
        case I2cTask:
#if !FRAXIS_DISABLE_HARDWARE_RETRIES &&                                    \
        (!FRAXIS_DISABLE_LCD2004 || !FRAXIS_DISABLE_MCP23017 ||                \
         !FRAXIS_DISABLE_DS3231)
            (void)GetContext().GetServices().GetI2c().RecoverBus(
                M00::DeviceSettings::I2C_PORT);
#endif
            break;

        case LedStripsTask:
#if !FRAXIS_DISABLE_LED_STRIPS
            for (uint8_t panelIndex = 0u;
                 panelIndex < M00::DeviceSettings::NUMBER_OF_LED_PANELS;
                 ++panelIndex)
            {
                (void)GetContext()
                    .GetLedStripsContext()
                    .GetWs2812Rmt(panelIndex)
                    .Initialize();
            }
#endif
            break;

        case SpiTask:
#if !FRAXIS_DISABLE_MICRO_SD_CARD
            if (!GetContext()
                     .GetSpiContext()
                     .GetSpiDeviceDriver()
                     .IsInitialized())
            {
                (void)GetContext()
                    .GetSpiContext()
                    .GetSpiDeviceDriver()
                    .Initialize();
            }
#endif
            break;

        default:
            break;
        }
    }

    /// @brief Builds all (most) instances used.
    /// @remarks The build order is not the same as the module numbers. The
    /// build order is
    /// - M90 Utilities
    /// - M80 Services
    /// - M00 System, Isolated instances (e.g. WatchDog and DiagnosticsManager)
    /// - M30 Queues
    /// - M50 Device Models (models are needed by M60 Device Drivers).
    /// - M60 Device Drivers, except the task drivers delegates as some need M50
    /// and/or M40.
    /// - M40 Domain Models, models themselves
    /// - M40 Domain Models, queue processors (depending on domain models)
    /// - M60 Device Drivers, device drivers delegates.
    ///
    /// This module does not build:
    /// - M20 Applications; these are built via the Orchestrator as the separate
    /// applications are built
    ///   dynamically within M20.
    /// - M10 Composition; this module, created by M00 Orchestrator.
    /// - M00 Orchestrator, instantiates/uses this module.
    void Builder::Build()
    {
        _context = std::make_unique<Context>();

        BuildUtilitiesContext();

        auto& utilities = GetContext().GetUtilities();
        M90::Algorithm::IAlgorithm& algorithm = utilities.GetAlgorithm();
        M90::Assert::IAssert& assert = utilities.GetAssert();
        M90::Container::IContainerUtilities& containerUtilities =
            utilities.GetContainerUtilities();
        M90::Log::ILog& log = utilities.GetLog();
        M90::Math::IMathUtilities& mathUtilities = utilities.GetMathUtilities();
        M90::String::IStringUtilities& stringUtilities =
            utilities.GetStringUtilities();
        M90::Time::ITimeUtilities& timeUtilities = utilities.GetTimeUtilities();

        BuildServicesContext();

        DiagnosticsTaskBuilder diagnosticsTaskBuilder;
        diagnosticsTaskBuilder.Build(
            GetContext().GetServices().GetRtos(),
            GetContext().GetDiagnosticsContext(), assert, log, stringUtilities,
            timeUtilities, GetContext().GetServices().GetUart(),
            GetContext().GetServices().GetNvs(), GetWatchDogRecoveryAction(),
            GetWatchDogRestartAction());

        I2cTaskBuilder i2cTaskBuilder;
        i2cTaskBuilder.Build(
            GetContext().GetI2cContext(),
            GetContext().GetDiagnosticsContext().GetWatchDog(),
            GetContext().GetServices().GetGpio(),
            GetContext().GetServices().GetI2c(),
            GetContext().GetServices().GetRtos(), 
            assert,
            containerUtilities, 
            log, 
            stringUtilities,
            timeUtilities);

        LedStripsTaskBuilder ledStripsTaskBuilder;
        ledStripsTaskBuilder.Build(
            GetContext().GetServices().GetRtos(),
            GetContext().GetServices().GetRmt(),
            GetContext().GetLedStripsContext(),
            GetContext().GetDiagnosticsContext().GetWatchDog(), 
            algorithm,
            assert, 
            log, 
            stringUtilities);

        PassiveBuzzerTaskBuilder passiveBuzzerTaskBuilder;
        passiveBuzzerTaskBuilder.Build(
            GetContext().GetServices().GetRtos(),
            GetContext().GetServices().GetPwm(),
            GetContext().GetPassiveBuzzerContext(),
            GetContext().GetDiagnosticsContext().GetWatchDog(),
            assert, 
            log,
            stringUtilities);

        SevenSegmentsDisplaysTaskBuilder sevenSegmentsDisplaysTaskBuilder;
        sevenSegmentsDisplaysTaskBuilder.Build(
            GetContext().GetServices().GetRtos(),
            GetContext().GetSevenSegmentsDisplaysContext(),
            GetContext().GetDiagnosticsContext().GetWatchDog(),
            GetContext().GetServices().GetGpio(), assert, log, stringUtilities,
            timeUtilities);

        SpiTaskBuilder spiTaskBuilder;
        spiTaskBuilder.Build(
            GetContext().GetServices().GetRtos(), GetContext().GetSpiContext(),
            GetContext().GetDiagnosticsContext().GetWatchDog(),
            GetContext().GetServices().GetSpi(),
            assert,
            log, 
            stringUtilities);

        ApplicationsTaskBuilder applicationsTaskBuilder;
        applicationsTaskBuilder.Build(
            GetContext().GetApplicationsContext(),
            GetContext().GetI2cContext().GetInputQueue(),
            GetContext().GetI2cContext().GetOutputQueue(),
            GetContext().GetLedStripsContext().GetQueue(),
            GetContext().GetPassiveBuzzerContext().GetQueue(),
            GetContext().GetSevenSegmentsDisplaysContext().GetQueue(),
            GetContext().GetSpiContext().GetInputQueue(),
            GetContext().GetSpiContext().GetOutputQueue(),
            GetContext().GetDiagnosticsContext().GetWatchDog(),
            GetContext().GetServices().GetRtos(),
            GetContext().GetServices().GetNvs(),
            GetContext().GetServices().GetRandom(), 
            assert,
            containerUtilities,
            log, 
            mathUtilities,
            stringUtilities, 
            timeUtilities);
    }

    void Builder::BuildUtilitiesContext()
    {
        auto& utilities = GetContext().GetUtilities();
        utilities.SetAlgorithm(std::make_unique<M90::Algorithm::Algorithm>());

        utilities.SetMathUtilities(std::make_unique<M90::Math::MathUtilities>());
        
        // TimeUtilities needs to be made before Log as it is an input parameter
        // for Assert.
        utilities.SetTimeUtilities(
            std::make_unique<M90::Time::TimeUtilities>());

        // Log needs to be made before Assert as it is an input parameter for
        // Assert.
        utilities.SetLog(
            std::make_unique<M90::Log::Log>(utilities.GetTimeUtilities()));
        utilities.SetAssert(
            std::make_unique<M90::Assert::Assert>(utilities.GetLog()));

        utilities.SetContainerUtilities(
            std::make_unique<M90::Container::ContainerUtilities>());
        utilities.SetStringUtilities(
            std::make_unique<M90::String::StringUtilities>(
                utilities.GetAssert()));
    }
} // namespace M10
