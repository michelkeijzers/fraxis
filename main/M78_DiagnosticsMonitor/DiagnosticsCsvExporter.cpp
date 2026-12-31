// @file DiagnosticsCsvExporter.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsCsvExporter.hpp"

#include <cstdio>
#include <string>
#include <string_view>

namespace
{
    using namespace M78;

    std::string EscapeField(std::string_view field)
    {
        bool needsQuotes = false;
        for (const char character : field)
        {
            if ((character == ',') || (character == '"') ||
                (character == '\n') || (character == '\r'))
            {
                needsQuotes = true;
                break;
            }
        }
        if (!needsQuotes)
        {
            return std::string(field);
        }

        std::string result;
        result.reserve(field.size() + 2u);
        result.push_back('"');
        for (const char character : field)
        {
            if (character == '"')
            {
                result += "\"\"";
            }
            else
            {
                result.push_back(character);
            }
        }
        result.push_back('"');
        return result;
    }

    void AppendRow(
        std::string& output,
        std::string_view category,
        std::string_view timeMs,
        std::string_view name,
        std::string_view metric,
        std::string_view value,
        std::string_view unit,
        std::string_view level,
        std::string_view text)
    {
        const std::string_view fields[] = {
            category, timeMs, name, metric, value, unit, level, text
        };
        for (size_t index = 0u; index < (sizeof(fields) / sizeof(fields[0]));
            ++index)
        {
            if (index > 0u)
            {
                output.push_back(',');
            }
            output += EscapeField(fields[index]);
        }
        output += "\r\n";
    }

    std::string FormatNumber(double value)
    {
        char buffer[32];
        std::snprintf(buffer, sizeof(buffer), "%.3f", value);
        return buffer;
    }

    std::string FormatUnsigned(uint64_t value)
    {
        return std::to_string(static_cast<unsigned long long>(value));
    }

    std::string LogLevelText(M30::Types::ELogLevel level)
    {
        switch (level)
        {
        case M30::Types::ELogLevel::Debug:
            return "Debug";
        case M30::Types::ELogLevel::Info:
            return "Info";
        case M30::Types::ELogLevel::Warning:
            return "Warn";
        case M30::Types::ELogLevel::Error:
            return "Error";
        case M30::Types::ELogLevel::Critical:
            return "Crit";
        default:
            return "?";
        }
    }

    std::string ApplicationStateText(M30::Types::EApplicationState state)
    {
        switch (state)
        {
        case M30::Types::EApplicationState::Idle:
            return "Idle";
        case M30::Types::EApplicationState::Running:
            return "Running";
        case M30::Types::EApplicationState::Paused:
            return "Paused";
        default:
            return "?";
        }
    }

    void AppendHistory(
        std::string& output,
        const char* category,
        const std::string& name,
        const char* metric,
        const char* unit,
        const History& history)
    {
        for (size_t index = 0u; index < history.Size(); ++index)
        {
            const HistorySample& sample = history.At(index);
            AppendRow(
                output,
                category,
                FormatUnsigned(sample.timeMs),
                name,
                metric,
                FormatNumber(sample.value),
                unit,
                "",
                "");
        }
    }
}

namespace M78
{
    std::string DiagnosticsCsvExporter::Export(const DiagnosticsModel& model)
    {
        std::string output =
            "category,timeMs,name,metric,value,unit,level,text\r\n";

        for (const auto& fact : model.GetSystemFacts())
        {
            AppendRow(output, "system", "", fact.first, "", "", "", "",
                fact.second);
        }

        for (const auto& entry : model.GetTasks())
        {
            const TaskState& task = entry.second;
            if (task.hasPriority)
            {
                AppendRow(output, "task", "", entry.first, "priority",
                    FormatUnsigned(task.priority), "", "", "");
            }
            if (task.hasCore)
            {
                AppendRow(output, "task", "", entry.first, "core",
                    FormatUnsigned(task.core), "", "", "");
            }
            if (task.hasStackTotal)
            {
                AppendRow(output, "task", "", entry.first, "stackTotal",
                    FormatUnsigned(task.stackTotal), "B", "", "");
            }
            for (const auto& fact : task.facts)
            {
                AppendRow(output, "taskFact", "", entry.first, fact.first,
                    "", "", "", fact.second);
            }
            AppendHistory(output, "taskStack", entry.first,
                "stackUsagePercent", "%", task.stackUsagePercentHistory);
        }

        for (const auto& entry : model.GetQueues())
        {
            const QueueState& queue = entry.second;
            if (queue.hasSample)
            {
                const std::string time = FormatUnsigned(queue.timeMs);
                AppendRow(output, "queue", time, entry.first, "filled",
                    FormatUnsigned(queue.filled), "items", "", "");
                AppendRow(output, "queue", time, entry.first, "capacity",
                    FormatUnsigned(queue.capacity), "items", "", "");
                AppendRow(output, "queue", time, entry.first, "dropped",
                    FormatUnsigned(queue.dropped), "items", "", "");
                AppendRow(output, "queue", time, entry.first, "fillPercent",
                    FormatNumber(queue.fillPercent), "%", "", "");
            }
            AppendHistory(output, "queueFill", entry.first, "fillPercent",
                "%", queue.fillPercentHistory);
        }

        const MemoryState& memory = model.GetMemory();
        AppendHistory(output, "memory", "SYS", "heapFree", "B",
            memory.heapFreeHistory);
        AppendHistory(output, "memory", "SYS", "heapMinFree", "B",
            memory.heapMinFreeHistory);
        AppendHistory(output, "memory", "SYS", "largestFreeBlock", "B",
            memory.largestFreeBlockHistory);
        if (memory.hasHeapTotal)
        {
            AppendHistory(output, "memory", "SYS", "heapUsagePercent", "%",
                memory.heapUsagePercentHistory);
        }

        for (const ApplicationStatus& status : model.GetApplicationHistory())
        {
            const std::string time = FormatUnsigned(status.timeMs);
            AppendRow(output, "application", time, status.appName, "state",
                "", "", "", ApplicationStateText(status.state));
            AppendRow(output, "application", time, status.appName,
                "timeInStateMs", FormatUnsigned(status.timeInStateMs), "ms",
                "", "");
        }

        for (const LogEntry& log : model.GetLogs())
        {
            AppendRow(output, "log", FormatUnsigned(log.timeMs), log.context,
                "", "", "", LogLevelText(log.level), log.text);
        }

        for (const Alert& alert : model.GetAlerts())
        {
            AppendRow(output, "alert", FormatUnsigned(alert.timeMs),
                alert.name, alert.metric, "", "",
                (alert.severity == EAlertSeverity::Error) ? "Error" : "Warning",
                alert.message);
        }

        return output;
    }
}
