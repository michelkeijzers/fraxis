// @file DiagnosticsModelTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "DiagnosticsTestHelpers.hpp"
#include "M78_DiagnosticsMonitor/DiagnosticsModel.hpp"

#include <cstdint>
#include <string>
#include <string_view>

namespace
{
    using M78::DiagnosticsModel;

    void FeedBody(DiagnosticsModel& model, std::string_view body)
    {
        const std::string line = diagnostics_test::MakeLine(body) + "\n";
        model.Feed(line);
    }

    std::string RepeatText(size_t length)
    {
        std::string text;
        text.reserve(length);
        for (size_t index = 0u; index < length; ++index)
        {
            text.push_back(static_cast<char>(
                'A' + static_cast<char>(index % 26u)));
        }
        return text;
    }

    TEST(M78DiagnosticsModel, EmitsShortTextLogsAndLevelAlerts)
    {
        DiagnosticsModel model;
        FeedBody(model, "#T|DIAG|1000|W|4|Warn");
        FeedBody(model, "#T|DIAG|1100|E|5|Error");
        FeedBody(model, "#T|DIAG|1200|C|4|Crit");
        FeedBody(model, "#T|DIAG|1300|I|4|Info");
        FeedBody(model, "#T|DIAG|1400|D|5|Debug");

        CHECK_EQ(model.GetLogs().size(), 5u);
        CHECK(model.GetLogs()[0].context == "DIAG");
        CHECK_EQ(model.GetLogs()[0].timeMs, 1000u);
        CHECK(model.GetLogs()[0].level == M30::Types::ELogLevel::Warning);
        CHECK(model.GetLogs()[0].text == "Warn");

        CHECK_EQ(model.GetAlerts().size(), 3u);
        CHECK(model.GetAlerts()[0].severity ==
            M78::EAlertSeverity::Warning);
        CHECK(model.GetAlerts()[0].metric == "log");
        CHECK(model.GetAlerts()[0].name == "DIAG");
        CHECK(model.GetAlerts()[0].message == "Warn");
        CHECK(model.GetAlerts()[1].severity == M78::EAlertSeverity::Error);
        CHECK(model.GetAlerts()[2].severity == M78::EAlertSeverity::Error);
        CHECK_EQ(model.GetDiagnosticLineCount(), 5u);
        CHECK_EQ(model.GetLastTimeMs(), 1400u);
    }

    TEST(M78DiagnosticsModel, AssemblesLongTextFromTextAndContinuations)
    {
        const std::string text = RepeatText(131u);
        const std::string first = text.substr(0u, 64u);
        const std::string second = text.substr(64u, 64u);
        const std::string third = text.substr(128u, 3u);

        DiagnosticsModel model;
        FeedBody(
            model,
            std::string("#T|DIAG|1234|W|") + std::to_string(text.size()) +
                "|" + first);
        CHECK(model.GetLogs().empty());
        CHECK(model.GetAlerts().empty());

        FeedBody(model, "#U|DIAG|1234|" + second);
        CHECK(model.GetLogs().empty());

        FeedBody(model, "#U|DIAG|1234|" + third);
        CHECK_EQ(model.GetLogs().size(), 1u);
        CHECK(model.GetLogs()[0].text == text);
        CHECK(model.GetLogs()[0].level == M30::Types::ELogLevel::Warning);
        CHECK_EQ(model.GetAlerts().size(), 1u);

        const std::string text128 = RepeatText(128u);
        DiagnosticsModel model128;
        FeedBody(
            model128,
            std::string("#T|SYS|10|I|128|") + text128.substr(0u, 64u));
        FeedBody(model128, "#U|SYS|10|" + text128.substr(64u, 64u));
        CHECK_EQ(model128.GetLogs().size(), 1u);
        CHECK(model128.GetLogs()[0].text == text128);
    }

    TEST(M78DiagnosticsModel, ConsoleDoesNotDropOpenTextAndOtherLinesDo)
    {
        const std::string text = RepeatText(131u);

        DiagnosticsModel consoleModel;
        FeedBody(
            consoleModel,
            "#T|DIAG|1234|I|131|" + text.substr(0u, 64u));
        consoleModel.Feed("console line between parts\n");
        FeedBody(consoleModel, "#U|DIAG|1234|" + text.substr(64u, 64u));
        FeedBody(consoleModel, "#U|DIAG|1234|" + text.substr(128u, 3u));
        CHECK_EQ(consoleModel.GetLogs().size(), 1u);
        CHECK(consoleModel.GetLogs()[0].text == text);
        CHECK_EQ(consoleModel.GetConsoleLines().size(), 1u);

        DiagnosticsModel droppedModel;
        FeedBody(
            droppedModel,
            "#T|DIAG|1234|I|131|" + text.substr(0u, 64u));
        FeedBody(droppedModel, "#K|I2C|1234|1536");
        FeedBody(droppedModel, "#U|DIAG|1234|" + text.substr(64u, 64u));
        FeedBody(droppedModel, "#U|DIAG|1234|" + text.substr(128u, 3u));
        CHECK(droppedModel.GetLogs().empty());

        DiagnosticsModel mismatchModel;
        FeedBody(
            mismatchModel,
            "#T|DIAG|1234|I|131|" + text.substr(0u, 64u));
        FeedBody(mismatchModel, "#U|APP|1234|" + text.substr(64u, 64u));
        FeedBody(mismatchModel, "#U|DIAG|1235|" + text.substr(64u, 64u));
        CHECK(mismatchModel.GetLogs().empty());
        FeedBody(mismatchModel, "#U|DIAG|1234|" + text.substr(64u, 64u));
        FeedBody(mismatchModel, "#U|DIAG|1234|" + text.substr(128u, 3u));
        CHECK_EQ(mismatchModel.GetLogs().size(), 1u);
        CHECK(mismatchModel.GetLogs()[0].text == text);

        DiagnosticsModel orphanModel;
        FeedBody(orphanModel, "#U|DIAG|1234|orphan");
        CHECK(orphanModel.GetLogs().empty());
        CHECK(orphanModel.GetAlerts().empty());
    }

    TEST(M78DiagnosticsModel, ComputesStackUsageAndAlerts)
    {
        DiagnosticsModel model;
        FeedBody(model, "#Y|I2C|0|priority=3");
        FeedBody(model, "#Y|I2C|0|core=1");
        FeedBody(model, "#Y|I2C|0|stackTotal=4096");
        FeedBody(model, "#Y|I2C|0|queue=I2CO,100");

        CHECK_EQ(model.GetTasks().size(), 1u);
        const auto taskIt = model.GetTasks().find("I2C");
        CHECK(taskIt != model.GetTasks().end());
        const M78::TaskState& task = taskIt->second;
        CHECK(task.hasPriority);
        CHECK_EQ(task.priority, 3u);
        CHECK(task.hasCore);
        CHECK_EQ(task.core, 1u);
        CHECK(task.hasStackTotal);
        CHECK_EQ(task.stackTotal, 4096u);
        CHECK_EQ(task.facts.size(), 4u);
        CHECK(model.GetTasks().at("I2C").facts.at("queue") == "I2CO,100");

        CHECK_EQ(model.GetQueues().size(), 1u);
        const M78::QueueState& queue = model.GetQueues().at("I2CO");
        CHECK(queue.context == "I2C");
        CHECK_EQ(queue.capacity, 100u);
        CHECK(!queue.hasSample);

        FeedBody(model, "#K|I2C|1000|1024");
        const M78::TaskState& updated = model.GetTasks().at("I2C");
        CHECK(updated.hasStack);
        CHECK_EQ(updated.stackFreeBytes, 1024u);
        CHECK(updated.stackUsagePercent.has_value());
        CHECK(*updated.stackUsagePercent == 75.0);
        CHECK_EQ(updated.stackUsagePercentHistory.Size(), 1u);
        CHECK(updated.stackUsagePercentHistory.Latest().value == 75.0);
        CHECK_EQ(updated.stackUsagePercentHistory.Latest().timeMs, 1000u);
        CHECK(model.GetAlerts().empty());

        FeedBody(model, "#K|I2C|2000|512");
        CHECK(*model.GetTasks().at("I2C").stackUsagePercent == 87.5);
        CHECK_EQ(model.GetTasks().at("I2C").stackUsagePercentHistory.Size(), 2u);
        CHECK_EQ(model.GetAlerts().size(), 1u);
        CHECK(model.GetAlerts()[0].severity == M78::EAlertSeverity::Warning);
        CHECK(model.GetAlerts()[0].metric == "stack");
        CHECK(model.GetAlerts()[0].name == "I2C");

        FeedBody(model, "#K|I2C|3000|500");
        CHECK_EQ(model.GetAlerts().size(), 1u);
        CHECK_EQ(model.GetTasks().at("I2C").stackUsagePercentHistory.Size(), 3u);

        FeedBody(model, "#K|I2C|4000|0");
        CHECK(*model.GetTasks().at("I2C").stackUsagePercent == 100.0);
        CHECK_EQ(model.GetAlerts().size(), 2u);
        CHECK(model.GetAlerts()[1].severity == M78::EAlertSeverity::Error);
        CHECK_EQ(model.GetTasks().at("I2C").stackUsagePercentHistory.Size(), 4u);
    }

    TEST(M78DiagnosticsModel, ComputesStackPercentWhenFactsArriveLater)
    {
        DiagnosticsModel model;
        FeedBody(model, "#K|I2C|1000|512");
        CHECK(!model.GetTasks().at("I2C").stackUsagePercent.has_value());
        CHECK(model.GetTasks().at("I2C").stackUsagePercentHistory.Empty());
        CHECK(model.GetAlerts().empty());

        FeedBody(model, "#Y|I2C|1100|stackTotal=4096");
        const M78::TaskState& task = model.GetTasks().at("I2C");
        CHECK(task.stackUsagePercent.has_value());
        CHECK(*task.stackUsagePercent == 87.5);
        CHECK_EQ(task.stackUsagePercentHistory.Size(), 1u);
        CHECK_EQ(task.stackUsagePercentHistory.At(0u).timeMs, 1000u);
        CHECK(task.stackUsagePercentHistory.At(0u).value == 87.5);
        CHECK_EQ(model.GetAlerts().size(), 1u);
        CHECK(model.GetAlerts()[0].severity == M78::EAlertSeverity::Warning);
        CHECK_EQ(model.GetAlerts()[0].timeMs, 1100u);

        FeedBody(model, "#Y|I2C|2500|stackTotal=4096");
        CHECK_EQ(model.GetTasks().at("I2C").stackUsagePercentHistory.Size(), 1u);
        CHECK_EQ(model.GetAlerts().size(), 1u);

        FeedBody(model, "#K|I2C|3000|8192");
        CHECK(*model.GetTasks().at("I2C").stackUsagePercent == 0.0);
        CHECK_EQ(model.GetTasks().at("I2C").stackUsagePercentHistory.Size(), 2u);
        CHECK_EQ(model.GetAlerts().size(), 1u);

        DiagnosticsModel zeroFreeModel;
        FeedBody(zeroFreeModel, "#K|I2C|1000|0");
        CHECK_EQ(zeroFreeModel.GetAlerts().size(), 1u);
        CHECK(zeroFreeModel.GetAlerts()[0].severity ==
            M78::EAlertSeverity::Error);
        CHECK(zeroFreeModel.GetAlerts()[0].metric == "stack");
    }

    TEST(M78DiagnosticsModel, ComputesQueueFillPercentAndAlerts)
    {
        DiagnosticsModel model;
        FeedBody(model, "#Y|DIAG|0|queue=DIAG,64");
        CHECK_EQ(model.GetQueues().size(), 1u);
        CHECK_EQ(model.GetQueues().at("DIAG").capacity, 64u);
        CHECK(!model.GetQueues().at("DIAG").hasSample);

        FeedBody(model, "#Q|DIAG|1000|DIAG|16|64|0");
        const M78::QueueState& first = model.GetQueues().at("DIAG");
        CHECK(first.hasSample);
        CHECK(first.context == "DIAG");
        CHECK_EQ(first.filled, 16u);
        CHECK_EQ(first.capacity, 64u);
        CHECK(first.fillPercent == 25.0);
        CHECK_EQ(first.fillPercentHistory.Size(), 1u);
        CHECK(model.GetAlerts().empty());

        FeedBody(model, "#Q|DIAG|2000|DIAG|52|64|0");
        CHECK(model.GetQueues().at("DIAG").fillPercent == 81.25);
        CHECK_EQ(model.GetAlerts().size(), 1u);
        CHECK(model.GetAlerts()[0].severity == M78::EAlertSeverity::Warning);
        CHECK(model.GetAlerts()[0].metric == "queue");
        CHECK(model.GetAlerts()[0].name == "DIAG");

        FeedBody(model, "#Q|DIAG|3000|DIAG|52|64|0");
        CHECK_EQ(model.GetAlerts().size(), 1u);

        FeedBody(model, "#Q|DIAG|4000|DIAG|64|64|0");
        CHECK_EQ(model.GetQueues().at("DIAG").fillPercent, 100.0);
        CHECK_EQ(model.GetAlerts().size(), 2u);
        CHECK(model.GetAlerts()[1].severity == M78::EAlertSeverity::Error);

        FeedBody(model, "#Q|DIAG|5000|DIAG|10|64|5");
        CHECK_EQ(model.GetAlerts().size(), 2u);
        CHECK_EQ(model.GetQueues().at("DIAG").dropped, 5u);
        CHECK_EQ(model.GetQueues().at("DIAG").fillPercentHistory.Size(), 5u);

        DiagnosticsModel droppedModel;
        FeedBody(droppedModel, "#Q|DIAG|1000|DIAG|10|64|1");
        CHECK_EQ(droppedModel.GetAlerts().size(), 1u);
        CHECK(droppedModel.GetAlerts()[0].severity ==
            M78::EAlertSeverity::Error);
        CHECK(droppedModel.GetAlerts()[0].message ==
            "Queue dropped messages");
    }

    TEST(M78DiagnosticsModel, ComputesHeapPercentAndAlertsWithTotalFact)
    {
        DiagnosticsModel model;
        FeedBody(model, "#M|SYS|1000|100000|90000|50000");

        const M78::MemoryState& first = model.GetMemory();
        CHECK(first.hasSample);
        CHECK_EQ(first.timeMs, 1000u);
        CHECK_EQ(first.heapFree, 100000u);
        CHECK_EQ(first.heapMinFree, 90000u);
        CHECK_EQ(first.largestFreeBlock, 50000u);
        CHECK_EQ(first.heapFreeHistory.Size(), 1u);
        CHECK_EQ(first.heapMinFreeHistory.Size(), 1u);
        CHECK_EQ(first.largestFreeBlockHistory.Size(), 1u);
        CHECK(!first.hasHeapTotal);
        CHECK(!first.heapUsagePercent.has_value());
        CHECK(first.heapUsagePercentHistory.Empty());
        CHECK(model.GetAlerts().empty());

        FeedBody(model, "#Y|SYS|1100|heapTotal=200000");
        CHECK(model.GetSystemFacts().at("heapTotal") == "200000");
        const M78::MemoryState& withTotal = model.GetMemory();
        CHECK(withTotal.hasHeapTotal);
        CHECK_EQ(withTotal.heapTotal, 200000u);
        CHECK(withTotal.heapUsagePercent.has_value());
        CHECK(*withTotal.heapUsagePercent == 50.0);
        CHECK_EQ(withTotal.heapUsagePercentHistory.Size(), 1u);
        CHECK_EQ(withTotal.heapUsagePercentHistory.At(0u).timeMs, 1000u);
        CHECK(withTotal.heapUsagePercentHistory.At(0u).value == 50.0);
        CHECK(model.GetAlerts().empty());

        FeedBody(model, "#M|SYS|2100|100000|80000|50000");
        CHECK_EQ(model.GetMemory().heapFreeHistory.Size(), 2u);
        CHECK_EQ(model.GetMemory().heapUsagePercentHistory.Size(), 2u);
        CHECK(model.GetMemory().heapUsagePercentHistory.Latest().value ==
            50.0);

        FeedBody(model, "#M|SYS|3100|10000|8000|5000");
        CHECK(*model.GetMemory().heapUsagePercent == 95.0);
        CHECK_EQ(model.GetAlerts().size(), 1u);
        CHECK(model.GetAlerts()[0].severity == M78::EAlertSeverity::Warning);
        CHECK(model.GetAlerts()[0].metric == "heap");

        FeedBody(model, "#M|SYS|4100|0|0|0");
        CHECK(*model.GetMemory().heapUsagePercent == 100.0);
        CHECK_EQ(model.GetAlerts().size(), 2u);
        CHECK(model.GetAlerts()[1].severity == M78::EAlertSeverity::Error);

        FeedBody(model, "#Y|SYS|5000|heapTotal=200000");
        CHECK_EQ(model.GetMemory().heapUsagePercentHistory.Size(), 4u);
        CHECK_EQ(model.GetAlerts().size(), 2u);
    }

    TEST(M78DiagnosticsModel, DoesNotComputeHeapPercentWithoutTotal)
    {
        DiagnosticsModel model;
        FeedBody(model, "#M|SYS|1000|5000|5000|500");
        CHECK(model.GetMemory().hasSample);
        CHECK(!model.GetMemory().hasHeapTotal);
        CHECK(!model.GetMemory().heapUsagePercent.has_value());
        CHECK(model.GetMemory().heapUsagePercentHistory.Empty());
        CHECK_EQ(model.GetMemory().heapFreeHistory.Size(), 1u);
        CHECK(model.GetAlerts().empty());

        FeedBody(model, "#M|SYS|2000|1000|1000|100");
        CHECK_EQ(model.GetMemory().heapFreeHistory.Size(), 2u);
        CHECK(!model.GetMemory().heapUsagePercent.has_value());
        CHECK(model.GetAlerts().empty());
    }

    TEST(M78DiagnosticsModel, TracksApplicationChangesAndLatestStatus)
    {
        DiagnosticsModel model;
        FeedBody(model, "#S|APP|1000|Pong|Running|100");
        CHECK(model.GetApplication().has_value());
        CHECK(model.GetApplication()->appName == "Pong");
        CHECK(model.GetApplication()->state ==
            M30::Types::EApplicationState::Running);
        CHECK_EQ(model.GetApplication()->timeInStateMs, 100u);
        CHECK_EQ(model.GetApplicationHistory().size(), 1u);

        FeedBody(model, "#S|APP|2000|Pong|Running|1100");
        CHECK_EQ(model.GetApplication()->timeMs, 2000u);
        CHECK_EQ(model.GetApplication()->timeInStateMs, 1100u);
        CHECK_EQ(model.GetApplicationHistory().size(), 1u);

        FeedBody(model, "#S|APP|3000|Pong|Paused|0");
        CHECK(model.GetApplication()->state ==
            M30::Types::EApplicationState::Paused);
        CHECK_EQ(model.GetApplicationHistory().size(), 2u);
        CHECK(model.GetApplicationHistory()[1].state ==
            M30::Types::EApplicationState::Paused);

        FeedBody(model, "#S|APP|4000|Menu|Running|0");
        CHECK_EQ(model.GetApplicationHistory().size(), 3u);
        CHECK(model.GetApplicationHistory()[2].appName == "Menu");
    }

    TEST(M78DiagnosticsModel, DetectsResetAndKeepsLogsAndAlerts)
    {
        DiagnosticsModel model;
        FeedBody(model, "#Y|SYS|0|chip=ESP32-S3");
        FeedBody(model, "#Y|SYS|0|heapTotal=200000");
        FeedBody(model, "#Y|I2C|0|stackTotal=4096");
        FeedBody(model, "#K|I2C|5000|1024");
        FeedBody(model, "#Q|DIAG|5100|DIAG|10|64|0");
        FeedBody(model, "#M|SYS|5200|100000|90000|50000");
        FeedBody(model, "#S|APP|5300|Pong|Running|100");
        FeedBody(model, "#T|DIAG|5400|W|4|Warn");

        CHECK_EQ(model.GetResetCount(), 0u);
        CHECK_EQ(model.GetLogs().size(), 1u);
        CHECK_EQ(model.GetAlerts().size(), 1u);
        CHECK(model.GetMemory().hasSample);
        CHECK(model.GetApplication().has_value());
        CHECK_EQ(model.GetQueues().size(), 1u);
        CHECK_EQ(model.GetSystemFacts().size(), 2u);

        FeedBody(model, "#K|I2C|5350|1024");
        CHECK_EQ(model.GetResetCount(), 0u);
        CHECK_EQ(model.GetTasks().at("I2C").stackUsagePercentHistory.Size(), 2u);
        CHECK_EQ(model.GetLastTimeMs(), 5400u);

        FeedBody(model, "#K|I2C|100|512");
        CHECK_EQ(model.GetResetCount(), 1u);
        CHECK(model.GetSystemFacts().empty());
        CHECK(model.GetQueues().empty());
        CHECK(!model.GetMemory().hasSample);
        CHECK(model.GetMemory().heapFreeHistory.Empty());
        CHECK(model.GetMemory().heapUsagePercentHistory.Empty());
        CHECK(!model.GetApplication().has_value());
        CHECK(model.GetApplicationHistory().empty());
        CHECK_EQ(model.GetLogs().size(), 1u);
        CHECK_EQ(model.GetAlerts().size(), 1u);
        CHECK_EQ(model.GetLastTimeMs(), 100u);
        CHECK(model.HasLastTimeMs());
        CHECK_EQ(model.GetTasks().size(), 1u);
        const M78::TaskState& resetTask = model.GetTasks().at("I2C");
        CHECK(resetTask.hasStack);
        CHECK_EQ(resetTask.stackFreeBytes, 512u);
        CHECK(!resetTask.hasStackTotal);
        CHECK(!resetTask.stackUsagePercent.has_value());
        CHECK(resetTask.stackUsagePercentHistory.Empty());

        FeedBody(model, "#Y|I2C|200|stackTotal=4096");
        CHECK_EQ(model.GetResetCount(), 1u);
        CHECK(model.GetTasks().at("I2C").stackUsagePercent.has_value());
        CHECK(*model.GetTasks().at("I2C").stackUsagePercent == 87.5);
        CHECK_EQ(model.GetTasks().at("I2C").stackUsagePercentHistory.Size(), 1u);
        CHECK_EQ(model.GetAlerts().size(), 2u);
        CHECK(model.GetAlerts()[1].severity == M78::EAlertSeverity::Warning);
    }

    TEST(M78DiagnosticsModel, ResendingInfoFactsKeepsHistories)
    {
        DiagnosticsModel model;
        FeedBody(model, "#Y|SYS|1000|chip=A");
        FeedBody(model, "#M|SYS|1100|100000|90000|50000");
        FeedBody(model, "#Y|SYS|1200|chip=A");
        FeedBody(model, "#K|I2C|1300|1024");
        FeedBody(model, "#Y|I2C|1400|stackTotal=4096");
        FeedBody(model, "#Y|I2C|1500|stackTotal=4096");

        CHECK_EQ(model.GetResetCount(), 0u);
        CHECK(model.GetSystemFacts().at("chip") == "A");
        CHECK_EQ(model.GetMemory().heapFreeHistory.Size(), 1u);
        CHECK_EQ(model.GetTasks().at("I2C").stackUsagePercentHistory.Size(), 1u);
        CHECK(model.GetTasks().at("I2C").stackUsagePercentHistory.Latest().value ==
            75.0);
        CHECK_EQ(model.GetAlerts().size(), 0u);
    }

    TEST(M78DiagnosticsModel, HistoryKeepsOnlyLatestSamples)
    {
        DiagnosticsModel model(3u);
        FeedBody(model, "#M|SYS|1000|100|90|80");
        FeedBody(model, "#M|SYS|2000|200|190|180");
        FeedBody(model, "#M|SYS|3000|300|290|280");
        FeedBody(model, "#M|SYS|4000|400|390|380");
        FeedBody(model, "#M|SYS|5000|500|490|480");

        const M78::History& history = model.GetMemory().heapFreeHistory;
        CHECK_EQ(history.Capacity(), 3u);
        CHECK_EQ(history.Size(), 3u);
        CHECK_EQ(history.At(0u).timeMs, 3000u);
        CHECK(history.At(0u).value == 300.0);
        CHECK_EQ(history.At(1u).timeMs, 4000u);
        CHECK(history.At(1u).value == 400.0);
        CHECK_EQ(history.Latest().timeMs, 5000u);
        CHECK(history.Latest().value == 500.0);
        CHECK_EQ(model.GetMemory().heapMinFreeHistory.Size(), 3u);
        CHECK_EQ(model.GetMemory().largestFreeBlockHistory.Size(), 3u);
    }

    TEST(M78DiagnosticsModel, FeedSplitsLinesAndCountsInvalidLines)
    {
        DiagnosticsModel model;
        const std::string line =
            diagnostics_test::MakeLine("#K|I2C|1000|1536");

        model.Feed(std::string("I (1) console\r\n") + line.substr(0u, 5u));
        CHECK_EQ(model.GetConsoleLines().size(), 1u);
        CHECK(model.GetConsoleLines()[0] == "I (1) console");
        CHECK_EQ(model.GetDiagnosticLineCount(), 0u);
        CHECK(model.GetTasks().empty());

        model.Feed(line.substr(5u) + "\n");
        CHECK_EQ(model.GetConsoleLines().size(), 1u);
        CHECK_EQ(model.GetDiagnosticLineCount(), 1u);
        CHECK_EQ(model.GetTasks().at("I2C").stackFreeBytes, 1536u);

        model.Feed("random console without hash\n");
        CHECK_EQ(model.GetConsoleLines().size(), 2u);
        CHECK(model.GetConsoleLines()[1] == "random console without hash");

        std::string bad = diagnostics_test::MakeLine("#K|I2C|2000|512");
        bad.back() = (bad.back() == '0') ? '1' : '0';
        model.Feed(bad + "\n");
        CHECK_EQ(model.GetInvalidLineCount(), 1u);
        CHECK_EQ(model.GetInvalidLines().size(), 1u);
        CHECK_EQ(model.GetDiagnosticLineCount(), 1u);
        CHECK_EQ(model.GetTasks().at("I2C").stackFreeBytes, 1536u);

        FeedBody(model, "#K|I2C|3000|256");
        CHECK_EQ(model.GetDiagnosticLineCount(), 2u);
        CHECK_EQ(model.GetTasks().at("I2C").stackFreeBytes, 256u);
    }

    TEST(M78DiagnosticsModel, LogsAreBoundedByMaxEntries)
    {
        DiagnosticsModel model(M78::History::DEFAULT_CAPACITY, 2u);
        FeedBody(model, "#T|DIAG|1000|I|3|one");
        FeedBody(model, "#T|DIAG|1100|I|3|two");
        FeedBody(model, "#T|DIAG|1200|I|5|three");

        CHECK_EQ(model.GetLogs().size(), 2u);
        CHECK(model.GetLogs()[0].text == "two");
        CHECK(model.GetLogs()[1].text == "three");
        CHECK(model.GetAlerts().empty());
    }

    TEST(M78DiagnosticsModel, IgnoresInvalidFactValues)
    {
        DiagnosticsModel model;
        FeedBody(model, "#Y|I2C|0|priority=abc");
        FeedBody(model, "#Y|I2C|0|core=1");
        FeedBody(model, "#Y|I2C|0|stackTotal=abc");
        FeedBody(model, "#Y|I2C|0|queue=NOCOMMA");
        FeedBody(model, "#Y|I2C|0|queue=BAD,abc");
        FeedBody(model, "#Y|I2C|0|queue=TOOLONGNAME,10");

        const M78::TaskState& task = model.GetTasks().at("I2C");
        CHECK(!task.hasPriority);
        CHECK(task.hasCore);
        CHECK_EQ(task.core, 1u);
        CHECK(!task.hasStackTotal);
        CHECK(task.facts.at("priority") == "abc");
        CHECK(task.facts.at("queue") == "TOOLONGNAME,10");
        CHECK(model.GetQueues().empty());
    }

    TEST(M78DiagnosticsModel, ReturnsConfiguredThresholds)
    {
        DiagnosticsModel defaultModel;
        CHECK(defaultModel.GetThresholds().stackWarningPercent == 80.0);
        CHECK(defaultModel.GetThresholds().stackErrorPercent == 100.0);
        CHECK(defaultModel.GetThresholds().queueWarningPercent == 80.0);
        CHECK(defaultModel.GetThresholds().queueErrorPercent == 100.0);
        CHECK(defaultModel.GetThresholds().heapWarningFreePercent == 10.0);
        CHECK(defaultModel.GetThresholds().heapErrorFreePercent == 0.0);

        M78::Thresholds thresholds;
        thresholds.stackWarningPercent = 60.0;
        thresholds.stackErrorPercent = 90.0;
        thresholds.queueWarningPercent = 70.0;
        thresholds.queueErrorPercent = 95.0;
        thresholds.heapWarningFreePercent = 25.0;
        thresholds.heapErrorFreePercent = 15.0;
        DiagnosticsModel model(
            M78::History::DEFAULT_CAPACITY,
            DiagnosticsModel::DEFAULT_MAX_ENTRIES,
            thresholds);
        CHECK(model.GetThresholds().stackWarningPercent == 60.0);
        CHECK(model.GetThresholds().stackErrorPercent == 90.0);
        CHECK(model.GetThresholds().queueWarningPercent == 70.0);
        CHECK(model.GetThresholds().queueErrorPercent == 95.0);
        CHECK(model.GetThresholds().heapWarningFreePercent == 25.0);
        CHECK(model.GetThresholds().heapErrorFreePercent == 15.0);
    }

    TEST(M78DiagnosticsModel, UsesConfiguredErrorThresholds)
    {
        M78::Thresholds thresholds;
        thresholds.stackErrorPercent = 90.0;
        thresholds.queueErrorPercent = 95.0;
        thresholds.heapErrorFreePercent = 10.0;
        DiagnosticsModel model(
            M78::History::DEFAULT_CAPACITY,
            DiagnosticsModel::DEFAULT_MAX_ENTRIES,
            thresholds);

        FeedBody(model, "#Y|SYS|0|heapTotal=1000");
        FeedBody(model, "#Y|I2C|0|stackTotal=1000");
        FeedBody(model, "#Y|DIAG|0|queue=DIAG,100");
        FeedBody(model, "#K|I2C|100|100");
        FeedBody(model, "#Q|DIAG|200|DIAG|95|100|0");
        FeedBody(model, "#M|SYS|300|100|100|100");

        CHECK_EQ(model.GetAlerts().size(), 3u);
        CHECK(model.GetAlerts()[0].metric == "stack");
        CHECK(model.GetAlerts()[0].severity == M78::EAlertSeverity::Error);
        CHECK(model.GetAlerts()[1].metric == "queue");
        CHECK(model.GetAlerts()[1].severity == M78::EAlertSeverity::Error);
        CHECK(model.GetAlerts()[2].metric == "heap");
        CHECK(model.GetAlerts()[2].severity == M78::EAlertSeverity::Error);
    }
}
