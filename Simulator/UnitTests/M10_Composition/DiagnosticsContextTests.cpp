// @file DiagnosticsContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M10_Composition/Diagnostics/DiagnosticsContext.hpp"
#include "../../../main/M00_System/DiagnosticsManager.hpp"
#include "../../../main/M00_System/Queues/DiagnosticsQueueReader.hpp"
#include "../../../main/M00_System/Queues/DiagnosticsQueueWriter.hpp"
#include "../../../main/M00_System/Tasks/DiagnosticsTask.hpp"
#include "../../../main/M00_System/WatchDog.hpp"
#include "../../../main/M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../../main/M81_RtosServices/RtosQueue/WindowsRtosQueue.hpp"
#include "../../../main/M81_RtosServices/RtosService/WindowsRtosService.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../main/M90_Utilities/Time/TimeUtilities.hpp"
#include "../M00_System/M00TestDoubles.hpp"
#include "../M90_Utilities/TestDoubles.hpp"
#include <memory>
#include <utility>

namespace M10::CompositionTests
{
    TEST(DiagnosticsContextTest, SettersStoreInstances)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities(assertion);
        M90::Time::TimeUtilities timeUtilities;
        M81::RtosService::WindowsRtosService rtosService(assertion);

        M81::RtosQueue::WindowsRtosQueue rtosQueue(
            assertion, 4, sizeof(uint32_t));

        auto queue = std::make_unique<M30::Diagnostics::DiagnosticsQueue>(
            rtosQueue);
        M00::UnitTests::RecordingUartService uart;
        auto diagnosticsManager =
            std::make_unique<M00::DiagnosticsManager>(
                assertion, stringUtilities, uart);
        auto queueWriter =
            std::make_unique<M00::Queues::DiagnosticsQueueWriter>(
                *queue, assertion, log, stringUtilities);
        auto watchDog = std::make_unique<M00::WatchDog>(
            *diagnosticsManager, *queueWriter, timeUtilities, assertion);
        auto queueReader =
            std::make_unique<M00::Queues::DiagnosticsQueueReader>(
                *queue, *watchDog, *diagnosticsManager, assertion, log,
                stringUtilities);
        auto task = std::make_unique<M00::Tasks::DiagnosticsTask>(
            *watchDog, *queueReader, *queueWriter, rtosService,
            timeUtilities, uart, assertion, log);

        M30::Diagnostics::DiagnosticsQueue* queuePtr = queue.get();
        M00::DiagnosticsManager* diagnosticsManagerPtr =
            diagnosticsManager.get();
        M00::Queues::DiagnosticsQueueWriter* queueWriterPtr =
            queueWriter.get();
        M00::WatchDog* watchDogPtr = watchDog.get();
        M00::Queues::DiagnosticsQueueReader* queueReaderPtr =
            queueReader.get();
        M00::Tasks::DiagnosticsTask* taskPtr = task.get();

        M10::Diagnostics::DiagnosticsContext context;
        context.SetQueue(std::move(queue));
        context.SetDiagnosticsManager(std::move(diagnosticsManager));
        context.SetQueueWriter(std::move(queueWriter));
        context.SetWatchDog(std::move(watchDog));
        context.SetQueueReader(std::move(queueReader));
        context.SetTask(std::move(task));

        context.SetRtosQueue(
            std::make_unique<M81::RtosQueue::WindowsRtosQueue>(
                assertion, 2, sizeof(uint32_t)));

        EXPECT_EQ(&context.GetQueue(), queuePtr);
        EXPECT_EQ(
            &context.GetDiagnosticsManager(), diagnosticsManagerPtr);
        EXPECT_EQ(&context.GetQueueWriter(), queueWriterPtr);
        EXPECT_EQ(&context.GetWatchDog(), watchDogPtr);
        EXPECT_EQ(&context.GetQueueReader(), queueReaderPtr);
        EXPECT_EQ(&context.GetTask(), taskPtr);
    }

    TEST(DiagnosticsContextTest, InitializeKeepsInstances)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities(assertion);
        M90::Time::TimeUtilities timeUtilities;
        M81::RtosService::WindowsRtosService rtosService(assertion);

        M81::RtosQueue::WindowsRtosQueue rtosQueue(
            assertion, 4, sizeof(uint32_t));

        auto queue = std::make_unique<M30::Diagnostics::DiagnosticsQueue>(
            rtosQueue);
        M00::UnitTests::RecordingUartService uart;
        auto diagnosticsManager =
            std::make_unique<M00::DiagnosticsManager>(
                assertion, stringUtilities, uart);
        auto queueWriter =
            std::make_unique<M00::Queues::DiagnosticsQueueWriter>(
                *queue, assertion, log, stringUtilities);
        auto watchDog = std::make_unique<M00::WatchDog>(
            *diagnosticsManager, *queueWriter, timeUtilities, assertion);
        auto queueReader =
            std::make_unique<M00::Queues::DiagnosticsQueueReader>(
                *queue, *watchDog, *diagnosticsManager, assertion, log,
                stringUtilities);
        auto task = std::make_unique<M00::Tasks::DiagnosticsTask>(
            *watchDog, *queueReader, *queueWriter, rtosService,
            timeUtilities, uart, assertion, log);

        M00::WatchDog* watchDogPtr = watchDog.get();

        M10::Diagnostics::DiagnosticsContext context;
        context.SetQueue(std::move(queue));
        context.SetDiagnosticsManager(std::move(diagnosticsManager));
        context.SetQueueWriter(std::move(queueWriter));
        context.SetWatchDog(std::move(watchDog));
        context.SetQueueReader(std::move(queueReader));
        context.SetTask(std::move(task));

        context.Initialize();

        EXPECT_EQ(&context.GetWatchDog(), watchDogPtr);
    }
}
