// @file DiagnosticsModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "DiagnosticsModel.hpp"

#include <algorithm>
#include <limits>

namespace
{
    bool TryParseUnsigned(
        std::string_view text,
        uint64_t maxValue,
        uint64_t& result)
    {
        if (text.empty())
        {
            return false;
        }

        uint64_t value = 0u;
        for (const char character : text)
        {
            if ((character < '0') || (character > '9'))
            {
                return false;
            }
            const uint64_t digit = static_cast<uint64_t>(character - '0');
            if (value > ((std::numeric_limits<uint64_t>::max() - digit) / 10u))
            {
                return false;
            }
            value = (value * 10u) + digit;
            if (value > maxValue)
            {
                return false;
            }
        }

        result = value;
        return true;
    }
}

namespace M78
{
    History::History(size_t capacity)
    : _capacity((capacity == 0u) ? 1u : capacity)
    {
    }

    void History::Push(uint64_t timeMs, double value)
    {
        _samples.push_back(HistorySample{ timeMs, value });
        while (_samples.size() > _capacity)
        {
            _samples.pop_front();
        }
    }

    void History::Clear()
    {
        _samples.clear();
    }

    size_t History::Size() const
    {
        return _samples.size();
    }

    size_t History::Capacity() const
    {
        return _capacity;
    }

    bool History::Empty() const
    {
        return _samples.empty();
    }

    const HistorySample& History::At(size_t index) const
    {
        return _samples[index];
    }

    const HistorySample& History::Latest() const
    {
        return _samples.back();
    }

    TaskState::TaskState(size_t historyCapacity)
    : stackUsagePercentHistory(historyCapacity)
    {
    }

    QueueState::QueueState(size_t historyCapacity)
    : fillPercentHistory(historyCapacity)
    {
    }

    MemoryState::MemoryState(size_t historyCapacity)
    : heapFreeHistory(historyCapacity),
      heapMinFreeHistory(historyCapacity),
      largestFreeBlockHistory(historyCapacity),
      heapUsagePercentHistory(historyCapacity)
    {
    }

    DiagnosticsModel::DiagnosticsModel(
        size_t historyCapacity,
        size_t maxEntries,
        const Thresholds& thresholds)
    : _historyCapacity(historyCapacity),
      _maxEntries(std::max<size_t>(1u, maxEntries)),
      _thresholds(thresholds),
      _memory(historyCapacity)
    {
    }

    void DiagnosticsModel::Feed(std::string_view bytes)
    {
        for (const char byte : bytes)
        {
            if (_discardUntilNewline)
            {
                if (byte == '\n')
                {
                    _discardUntilNewline = false;
                }
                continue;
            }

            if (byte == '\n')
            {
                std::string line = _pendingLine;
                _pendingLine.clear();
                if (!line.empty() && (line.back() == '\r'))
                {
                    line.pop_back();
                }
                ProcessLine(line);
                continue;
            }

            _pendingLine.push_back(byte);
            if (_pendingLine.size() > MAX_PENDING_LINE_LENGTH)
            {
                ++_invalidLineCount;
                AppendBounded(_invalidLines, _pendingLine);
                _pendingLine.clear();
                _discardUntilNewline = true;
            }
        }
    }

    void DiagnosticsModel::ProcessLine(std::string_view line)
    {
        while (!line.empty() &&
            ((line.back() == '\n') || (line.back() == '\r')))
        {
            line.remove_suffix(1u);
        }

        const ParsedDiagnosticsLine parsed =
            DiagnosticsLineParser::ParseLine(line);
        if (parsed.kind == EDiagnosticsLineKind::Empty)
        {
            return;
        }
        if (parsed.kind == EDiagnosticsLineKind::Console)
        {
            AppendBounded(_consoleLines, std::string(line));
            return;
        }
        if (parsed.kind == EDiagnosticsLineKind::Invalid)
        {
            ++_invalidLineCount;
            AppendBounded(_invalidLines, std::string(line));
            return;
        }

        ++_diagnosticLineCount;
        if (_hasLastTimeMs && (parsed.timeMs < _lastTimeMs) &&
            ((_lastTimeMs - parsed.timeMs) > RESET_TIME_DROP_MS))
        {
            HandleReset(parsed.timeMs);
        }
        else if (!_hasLastTimeMs || (parsed.timeMs > _lastTimeMs))
        {
            _lastTimeMs = parsed.timeMs;
            _hasLastTimeMs = true;
        }

        ProcessValidLine(parsed);
    }

    const std::map<std::string, std::string>&
        DiagnosticsModel::GetSystemFacts() const
    {
        return _systemFacts;
    }

    const Thresholds& DiagnosticsModel::GetThresholds() const
    {
        return _thresholds;
    }

    const std::map<std::string, TaskState>& DiagnosticsModel::GetTasks() const
    {
        return _tasks;
    }

    const std::map<std::string, QueueState>& DiagnosticsModel::GetQueues() const
    {
        return _queues;
    }

    const MemoryState& DiagnosticsModel::GetMemory() const
    {
        return _memory;
    }

    const std::optional<ApplicationStatus>&
        DiagnosticsModel::GetApplication() const
    {
        return _application;
    }

    const std::vector<ApplicationStatus>&
        DiagnosticsModel::GetApplicationHistory() const
    {
        return _applicationHistory;
    }

    const std::vector<LogEntry>& DiagnosticsModel::GetLogs() const
    {
        return _logs;
    }

    const std::vector<Alert>& DiagnosticsModel::GetAlerts() const
    {
        return _alerts;
    }

    const std::vector<std::string>& DiagnosticsModel::GetConsoleLines() const
    {
        return _consoleLines;
    }

    const std::vector<std::string>& DiagnosticsModel::GetInvalidLines() const
    {
        return _invalidLines;
    }

    uint64_t DiagnosticsModel::GetInvalidLineCount() const
    {
        return _invalidLineCount;
    }

    uint64_t DiagnosticsModel::GetDiagnosticLineCount() const
    {
        return _diagnosticLineCount;
    }

    uint64_t DiagnosticsModel::GetResetCount() const
    {
        return _resetCount;
    }

    uint64_t DiagnosticsModel::GetLastTimeMs() const
    {
        return _lastTimeMs;
    }

    bool DiagnosticsModel::HasLastTimeMs() const
    {
        return _hasLastTimeMs;
    }

    TaskState& DiagnosticsModel::GetOrCreateTask(const std::string& context)
    {
        return _tasks.try_emplace(context, _historyCapacity).first->second;
    }

    QueueState& DiagnosticsModel::GetOrCreateQueue(const std::string& queueName)
    {
        return _queues.try_emplace(queueName, _historyCapacity).first->second;
    }

    void DiagnosticsModel::ProcessValidLine(
        const ParsedDiagnosticsLine& line)
    {
        if (line.kind == EDiagnosticsLineKind::Text)
        {
            HandleText(line);
            return;
        }
        if (line.kind == EDiagnosticsLineKind::TextContinuation)
        {
            HandleTextContinuation(line);
            return;
        }

        _openText.reset();

        switch (line.kind)
        {
        case EDiagnosticsLineKind::Info:
            HandleInfo(line);
            break;
        case EDiagnosticsLineKind::Stack:
            HandleStack(line);
            break;
        case EDiagnosticsLineKind::Memory:
            HandleMemory(line);
            break;
        case EDiagnosticsLineKind::Queue:
            HandleQueue(line);
            break;
        case EDiagnosticsLineKind::Application:
            HandleApplication(line);
            break;
        default:
            break;
        }
    }

    void DiagnosticsModel::HandleText(const ParsedDiagnosticsLine& line)
    {
        OpenText text;
        text.timeMs = line.timeMs;
        text.context = line.context;
        text.level = line.logLevel;
        text.totalLength = line.totalLength;
        text.text = line.text;

        if (text.text.size() == static_cast<size_t>(text.totalLength))
        {
            EmitLog(text);
            _openText.reset();
            return;
        }

        _openText = std::move(text);
    }

    void DiagnosticsModel::HandleTextContinuation(
        const ParsedDiagnosticsLine& line)
    {
        if (!_openText.has_value())
        {
            return;
        }
        OpenText& text = *_openText;
        if ((text.context != line.context) || (text.timeMs != line.timeMs))
        {
            return;
        }

        const size_t newSize = text.text.size() + line.text.size();
        if (newSize > static_cast<size_t>(text.totalLength))
        {
            _openText.reset();
            return;
        }

        text.text += line.text;
        if (text.text.size() == static_cast<size_t>(text.totalLength))
        {
            OpenText complete = std::move(*_openText);
            _openText.reset();
            EmitLog(complete);
        }
    }

    void DiagnosticsModel::EmitLog(const OpenText& text)
    {
        LogEntry entry;
        entry.timeMs = text.timeMs;
        entry.context = text.context;
        entry.level = text.level;
        entry.text = text.text;
        AppendBounded(_logs, std::move(entry));

        if (text.level == M30::Types::ELogLevel::Warning)
        {
            AddAlert(
                EAlertSeverity::Warning, text.timeMs, "log", text.context,
                text.text);
        }
        else if ((text.level == M30::Types::ELogLevel::Error) ||
            (text.level == M30::Types::ELogLevel::Critical))
        {
            AddAlert(
                EAlertSeverity::Error, text.timeMs, "log", text.context,
                text.text);
        }
    }

    void DiagnosticsModel::HandleInfo(const ParsedDiagnosticsLine& line)
    {
        if (line.context == "SYS")
        {
            _systemFacts[line.infoKey] = line.infoValue;
            if (line.infoKey == "heapTotal")
            {
                uint64_t total = 0u;
                if (TryParseUnsigned(
                    line.infoValue, std::numeric_limits<uint32_t>::max(),
                    total) && (total > 0u))
                {
                    _memory.hasHeapTotal = true;
                    _memory.heapTotal = static_cast<uint32_t>(total);
                    UpdateHeapPercent();
                    if (_memory.hasSample &&
                        _memory.heapUsagePercent.has_value() &&
                        _memory.heapUsagePercentHistory.Empty())
                    {
                        _memory.heapUsagePercentHistory.Push(
                            _memory.timeMs, *_memory.heapUsagePercent);
                    }
                    EvaluateHeapAlert(line.timeMs);
                }
            }
            return;
        }

        TaskState& task = GetOrCreateTask(line.context);
        task.facts[line.infoKey] = line.infoValue;

        if (line.infoKey == "priority")
        {
            uint64_t value = 0u;
            if (TryParseUnsigned(
                line.infoValue, std::numeric_limits<uint32_t>::max(), value))
            {
                task.hasPriority = true;
                task.priority = static_cast<uint32_t>(value);
            }
        }
        else if (line.infoKey == "core")
        {
            uint64_t value = 0u;
            if (TryParseUnsigned(
                line.infoValue, std::numeric_limits<uint32_t>::max(), value))
            {
                task.hasCore = true;
                task.core = static_cast<uint32_t>(value);
            }
        }
        else if (line.infoKey == "stackTotal")
        {
            uint64_t value = 0u;
            if (TryParseUnsigned(
                line.infoValue, std::numeric_limits<uint32_t>::max(), value))
            {
                task.hasStackTotal = true;
                task.stackTotal = static_cast<uint32_t>(value);
                UpdateStackPercent(task);
                if (task.stackUsagePercent.has_value() &&
                    task.stackUsagePercentHistory.Empty())
                {
                    task.stackUsagePercentHistory.Push(
                        task.stackTimeMs, *task.stackUsagePercent);
                }
                EvaluateStackAlert(task, line.context, line.timeMs);
            }
        }
        else if (line.infoKey == "queue")
        {
            const size_t comma = line.infoValue.find(',');
            if (comma == std::string::npos)
            {
                return;
            }
            const std::string queueName = line.infoValue.substr(0u, comma);
            uint64_t capacity = 0u;
            if (queueName.empty() || (queueName.size() > 4u) ||
                !TryParseUnsigned(
                    std::string_view(line.infoValue).substr(comma + 1u),
                    std::numeric_limits<uint16_t>::max(), capacity))
            {
                return;
            }
            QueueState& queue = GetOrCreateQueue(queueName);
            queue.context = line.context;
            if (!queue.hasSample)
            {
                queue.capacity = static_cast<uint32_t>(capacity);
            }
        }
    }

    void DiagnosticsModel::HandleStack(const ParsedDiagnosticsLine& line)
    {
        TaskState& task = GetOrCreateTask(line.context);
        task.hasStack = true;
        task.stackTimeMs = line.timeMs;
        task.stackFreeBytes = line.freeBytes;
        UpdateStackPercent(task);
        if (task.stackUsagePercent.has_value())
        {
            task.stackUsagePercentHistory.Push(
                line.timeMs, *task.stackUsagePercent);
        }
        EvaluateStackAlert(task, line.context, line.timeMs);
    }

    void DiagnosticsModel::HandleMemory(const ParsedDiagnosticsLine& line)
    {
        MemoryState& memory = _memory;
        memory.hasSample = true;
        memory.timeMs = line.timeMs;
        memory.heapFree = line.heapFree;
        memory.heapMinFree = line.heapMinFree;
        memory.largestFreeBlock = line.largestFreeBlock;
        memory.heapFreeHistory.Push(
            line.timeMs, static_cast<double>(line.heapFree));
        memory.heapMinFreeHistory.Push(
            line.timeMs, static_cast<double>(line.heapMinFree));
        memory.largestFreeBlockHistory.Push(
            line.timeMs, static_cast<double>(line.largestFreeBlock));
        UpdateHeapPercent();
        if (memory.heapUsagePercent.has_value())
        {
            memory.heapUsagePercentHistory.Push(
                line.timeMs, *memory.heapUsagePercent);
        }
        EvaluateHeapAlert(line.timeMs);
    }

    void DiagnosticsModel::HandleQueue(const ParsedDiagnosticsLine& line)
    {
        QueueState& queue = GetOrCreateQueue(line.queueName);
        queue.context = line.context;
        queue.hasSample = true;
        queue.timeMs = line.timeMs;
        queue.filled = line.filled;
        queue.capacity = line.capacity;
        queue.dropped = line.dropped;
        queue.fillPercent = (queue.capacity > 0u)
            ? (static_cast<double>(queue.filled) * 100.0 /
                static_cast<double>(queue.capacity))
            : 0.0;
        queue.fillPercentHistory.Push(line.timeMs, queue.fillPercent);
        EvaluateQueueAlert(queue, line.queueName, line.timeMs);
    }

    void DiagnosticsModel::HandleApplication(
        const ParsedDiagnosticsLine& line)
    {
        ApplicationStatus status;
        status.timeMs = line.timeMs;
        status.appName = line.appName;
        status.state = line.appState;
        status.timeInStateMs = line.timeInStateMs;

        const bool changed = !_application.has_value() ||
            (_application->appName != status.appName) ||
            (_application->state != status.state);
        if (changed)
        {
            AppendBounded(_applicationHistory, status);
        }
        _application = status;
    }

    void DiagnosticsModel::UpdateStackPercent(TaskState& task)
    {
        task.stackUsagePercent.reset();
        if (task.hasStackTotal && (task.stackTotal > 0u) && task.hasStack)
        {
            double usedPercent = 0.0;
            if (task.stackFreeBytes < task.stackTotal)
            {
                usedPercent =
                    static_cast<double>(task.stackTotal - task.stackFreeBytes) *
                    100.0 / static_cast<double>(task.stackTotal);
            }
            task.stackUsagePercent = usedPercent;
        }
    }

    void DiagnosticsModel::UpdateHeapPercent()
    {
        _memory.heapUsagePercent.reset();
        if (_memory.hasSample && _memory.hasHeapTotal &&
            (_memory.heapTotal > 0u))
        {
            double usedPercent = 0.0;
            if (_memory.heapFree < _memory.heapTotal)
            {
                usedPercent =
                    static_cast<double>(_memory.heapTotal - _memory.heapFree) *
                    100.0 / static_cast<double>(_memory.heapTotal);
            }
            _memory.heapUsagePercent = usedPercent;
        }
    }

    void DiagnosticsModel::EvaluateStackAlert(
        const TaskState& task,
        const std::string& context,
        uint64_t timeMs)
    {
        EAlertLevel level = EAlertLevel::Normal;
        std::string warningMessage = "Stack usage above warning threshold";
        std::string errorMessage = "Stack free bytes is 0";

        if (task.hasStack)
        {
            if (task.stackFreeBytes == 0u)
            {
                level = EAlertLevel::Error;
            }
            else if (task.hasStackTotal && (task.stackTotal > 0u) &&
                task.stackUsagePercent.has_value())
            {
                errorMessage = "Stack usage at error threshold";
                if (*task.stackUsagePercent >=
                    _thresholds.stackErrorPercent)
                {
                    level = EAlertLevel::Error;
                }
                else if (*task.stackUsagePercent >=
                    _thresholds.stackWarningPercent)
                {
                    level = EAlertLevel::Warning;
                }
            }
        }

        UpdateAlertLevel(
            _stackAlertLevels, context, level, timeMs, "stack", context,
            warningMessage, errorMessage);
    }

    void DiagnosticsModel::EvaluateQueueAlert(
        const QueueState& queue,
        const std::string& queueName,
        uint64_t timeMs)
    {
        EAlertLevel level = EAlertLevel::Normal;
        std::string warningMessage = "Queue fill above warning threshold";
        std::string errorMessage = "Queue is full";

        if (queue.dropped > 0u)
        {
            level = EAlertLevel::Error;
            errorMessage = "Queue dropped messages";
        }
        else if (queue.capacity == 0u)
        {
            if (queue.filled > 0u)
            {
                level = EAlertLevel::Error;
            }
        }
        else if ((queue.filled >= queue.capacity) ||
            (queue.fillPercent >= _thresholds.queueErrorPercent))
        {
            level = EAlertLevel::Error;
        }
        else if (queue.fillPercent >= _thresholds.queueWarningPercent)
        {
            level = EAlertLevel::Warning;
        }

        UpdateAlertLevel(
            _queueAlertLevels, queueName, level, timeMs, "queue", queueName,
            warningMessage, errorMessage);
    }

    void DiagnosticsModel::EvaluateHeapAlert(uint64_t timeMs)
    {
        EAlertLevel level = EAlertLevel::Normal;
        if (_memory.hasSample)
        {
            if (_memory.heapFree == 0u)
            {
                level = EAlertLevel::Error;
            }
            else if (_memory.hasHeapTotal && (_memory.heapTotal > 0u))
            {
                const double freePercent =
                    static_cast<double>(_memory.heapFree) * 100.0 /
                    static_cast<double>(_memory.heapTotal);
                if (freePercent <= _thresholds.heapErrorFreePercent)
                {
                    level = EAlertLevel::Error;
                }
                else if (freePercent < _thresholds.heapWarningFreePercent)
                {
                    level = EAlertLevel::Warning;
                }
            }
        }

        if (level == _heapAlertLevel)
        {
            return;
        }
        _heapAlertLevel = level;

        if (level == EAlertLevel::Warning)
        {
            AddAlert(
                EAlertSeverity::Warning, timeMs, "heap", "heap",
                "Heap free below warning threshold");
        }
        else if (level == EAlertLevel::Error)
        {
            AddAlert(
                EAlertSeverity::Error, timeMs, "heap", "heap",
                "Heap free below error threshold");
        }
    }

    void DiagnosticsModel::UpdateAlertLevel(
        std::map<std::string, EAlertLevel>& levels,
        const std::string& key,
        EAlertLevel newLevel,
        uint64_t timeMs,
        const std::string& metric,
        const std::string& name,
        const std::string& warningMessage,
        const std::string& errorMessage)
    {
        const auto it = levels.find(key);
        const EAlertLevel oldLevel =
            (it == levels.end()) ? EAlertLevel::Normal : it->second;
        if (newLevel == oldLevel)
        {
            return;
        }

        levels[key] = newLevel;
        if (newLevel == EAlertLevel::Warning)
        {
            AddAlert(
                EAlertSeverity::Warning, timeMs, metric, name, warningMessage);
        }
        else if (newLevel == EAlertLevel::Error)
        {
            AddAlert(EAlertSeverity::Error, timeMs, metric, name, errorMessage);
        }
    }

    void DiagnosticsModel::AddAlert(
        EAlertSeverity severity,
        uint64_t timeMs,
        const std::string& metric,
        const std::string& name,
        const std::string& message)
    {
        Alert alert;
        alert.timeMs = timeMs;
        alert.severity = severity;
        alert.metric = metric;
        alert.name = name;
        alert.message = message;
        AppendBounded(_alerts, std::move(alert));
    }

    void DiagnosticsModel::HandleReset(uint64_t firstTimeMs)
    {
        ++_resetCount;
        _systemFacts.clear();
        _tasks.clear();
        _queues.clear();
        _memory = MemoryState(_historyCapacity);
        _application.reset();
        _applicationHistory.clear();
        _openText.reset();
        _stackAlertLevels.clear();
        _queueAlertLevels.clear();
        _heapAlertLevel = EAlertLevel::Normal;
        _lastTimeMs = firstTimeMs;
        _hasLastTimeMs = true;
    }
}
