// @file DiagnosticsTaskBuilder.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsTaskBuilder.hpp"
#include "../../M00_System/DeviceSettings.hpp"
#include "../../M80_Services/UartService/IUartService.hpp"
#include "../../M00_System/Queues/DiagnosticsQueueReader.hpp"
#include "../../M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "../../M00_System/Tasks/DiagnosticsTask.hpp"
#include "../../M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M81_RtosServices/RtosService/IRtosService.hpp"
#include "../../M90_Utilities/Log/ILog.hpp"
#include "DiagnosticsContext.hpp"
#include <memory>
#include <utility>

namespace M10::Diagnostics
{
using M00::DiagnosticsManager;
using M00::Queues::DiagnosticsQueueReader;
using M00::Queues::DiagnosticsQueueWriter;
using M00::Tasks::DiagnosticsTask;
using M00::WatchDog;
}

namespace M10::Diagnostics
{
    void DiagnosticsTaskBuilder::Build(
        M81::RtosService::IRtosService& rtosService,
        DiagnosticsContext& context, 
        M90::Assert::IAssert& assert, 
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities,
        M80::UartService::IUartService& uart,
        M00::WatchDog::RecoveryAction recoveryAction,
        M00::WatchDog::RestartAction restartAction)
    {
        uart.Initialize(
            M00::DeviceSettings::UART_PC_PORT,
            M00::DeviceSettings::PIN_UART_PC_TX,
            M00::DeviceSettings::PIN_UART_PC_RX,
            M00::DeviceSettings::UART_BAUD_RATE,
            M00::DeviceSettings::UART_RX_BUFFER_SIZE,
            M00::DeviceSettings::UART_TX_BUFFER_SIZE);

        std::unique_ptr<M81::RtosQueue::RtosQueue> rtosQueue =
            rtosService.CreateQueue(
                M30::Diagnostics::DiagnosticsQueue::MESSAGE_QUEUE_LENGTH,
                M30::Diagnostics::DiagnosticsQueue::MESSAGE_QUEUE_ITEM_SIZE);
        context.SetQueue(
            std::make_unique<M30::Diagnostics::DiagnosticsQueue>(*rtosQueue));
        context.SetRtosQueue(std::move(rtosQueue));

        context.SetDiagnosticsManager(
            std::make_unique<DiagnosticsManager>(
                assert, stringUtilities, uart));

        context.SetQueueWriter(std::make_unique<DiagnosticsQueueWriter>(
            context.GetQueue(), assert, log, stringUtilities));

        // Create the watchdog before the queue reader that references it.
        context.SetWatchDog(std::make_unique<WatchDog>(
            context.GetDiagnosticsManager(), context.GetQueueWriter(),
            timeUtilities, assert, recoveryAction, restartAction));

        context.SetQueueReader(std::make_unique<DiagnosticsQueueReader>(
            context.GetQueue(), context.GetWatchDog(),
            context.GetDiagnosticsManager(), assert, log, stringUtilities));

        log.SetDiagnostics(context.GetQueue(), context.GetQueueWriter());

        CreateTask(context, rtosService, timeUtilities, assert, log, uart);
    }

    void DiagnosticsTaskBuilder::CreateTask(
        DiagnosticsContext& context,
        M81::RtosService::IRtosService& rtosService,
        M90::Time::ITimeUtilities& timeUtilities,
        M90::Assert::IAssert& assert, M90::Log::ILog& log,
        M80::UartService::IUartService& uart)
    {
        constexpr const char *TASK_NAME = "Diagnostics Task";
        constexpr uint16_t TASK_STACK_SIZE = 8192;
        // Run above the other tasks so the watchdog check still runs when a
        // lower-priority task is busy.
        constexpr uint8_t TASK_PRIORITY = 4;
        constexpr uint8_t TASK_CORE = 1;

        context.SetTask(std::make_unique<DiagnosticsTask>(
            context.GetWatchDog(), context.GetQueueReader(),
            context.GetQueueWriter(), rtosService, timeUtilities, uart,
            assert, log));

        std::unique_ptr<M81::RtosTask::IRtosTask> rtosTask =
            rtosService.CreateTask(
                DiagnosticsTask::TaskEntry, TASK_NAME, TASK_STACK_SIZE,
                TASK_PRIORITY, TASK_CORE, &(context.GetTask()));

        context.GetTask().SetRtosTask(std::move(rtosTask));
        context.GetWatchDog().RegisterTaskInfo(
            M30::Types::ETaskId::DiagnosticsTask,
            TASK_PRIORITY, TASK_CORE, TASK_STACK_SIZE,
            DiagnosticsTask::TASK_QUEUES);
    }
} // namespace M10::Diagnostics
