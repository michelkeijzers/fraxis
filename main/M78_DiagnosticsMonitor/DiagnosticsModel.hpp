// @file DiagnosticsModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "DiagnosticsLineParser.hpp"

#include <cstddef>
#include <cstdint>
#include <deque>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace M78
{
    /// @brief Editable alert thresholds. Set in percent of the total.
    /// @details Stack and queue limits are usage percentages. Heap limits
    /// are free percentages of heapTotal.
    struct Thresholds
    {
        double stackWarningPercent = 80.0;
        double stackErrorPercent = 100.0;
        double queueWarningPercent = 80.0;
        double queueErrorPercent = 100.0;
        double heapWarningFreePercent = 10.0;
        double heapErrorFreePercent = 0.0;
    };

    struct HistorySample
    {
        uint64_t timeMs = 0u;
        double value = 0.0;
    };

    /// @brief Bounded series of samples, oldest first.
    class History
    {
    public:
        static constexpr size_t DEFAULT_CAPACITY = 3600u;

        explicit History(size_t capacity = DEFAULT_CAPACITY);

        void Push(uint64_t timeMs, double value);
        void Clear();
        size_t Size() const;
        size_t Capacity() const;
        bool Empty() const;
        const HistorySample& At(size_t index) const;
        const HistorySample& Latest() const;

    private:
        size_t _capacity;
        std::deque<HistorySample> _samples;
    };

    /// @brief Fixed task facts and current stack data.
    struct TaskState
    {
        explicit TaskState(size_t historyCapacity = History::DEFAULT_CAPACITY);

        bool hasPriority = false;
        uint32_t priority = 0u;
        bool hasCore = false;
        uint32_t core = 0u;
        bool hasStackTotal = false;
        uint32_t stackTotal = 0u;

        bool hasStack = false;
        uint64_t stackTimeMs = 0u;
        /// @brief Lowest free stack bytes since boot, from the last K line.
        uint32_t stackFreeBytes = 0u;
        /// @brief Worst-case stack usage since boot, if stackTotal is known.
        std::optional<double> stackUsagePercent;
        History stackUsagePercentHistory;

        std::map<std::string, std::string> facts;
    };

    /// @brief Queue data from Q lines and queue capacity facts.
    struct QueueState
    {
        explicit QueueState(size_t historyCapacity = History::DEFAULT_CAPACITY);

        std::string context;
        uint32_t capacity = 0u;
        uint32_t filled = 0u;
        uint32_t dropped = 0u;
        bool hasSample = false;
        uint64_t timeMs = 0u;
        double fillPercent = 0.0;
        History fillPercentHistory;
    };

    /// @brief Heap data from M lines and the optional heapTotal system fact.
    struct MemoryState
    {
        explicit MemoryState(size_t historyCapacity = History::DEFAULT_CAPACITY);

        bool hasSample = false;
        uint64_t timeMs = 0u;
        uint32_t heapFree = 0u;
        uint32_t heapMinFree = 0u;
        uint32_t largestFreeBlock = 0u;

        bool hasHeapTotal = false;
        uint32_t heapTotal = 0u;
        std::optional<double> heapUsagePercent;
        History heapFreeHistory;
        History heapMinFreeHistory;
        History largestFreeBlockHistory;
        History heapUsagePercentHistory;
    };

    struct ApplicationStatus
    {
        uint64_t timeMs = 0u;
        std::string appName;
        M30::Types::EApplicationState state = M30::Types::EApplicationState::Idle;
        uint32_t timeInStateMs = 0u;
    };

    struct LogEntry
    {
        uint64_t timeMs = 0u;
        std::string context;
        M30::Types::ELogLevel level = M30::Types::ELogLevel::Info;
        std::string text;
    };

    enum class EAlertSeverity : uint8_t
    {
        Warning,
        Error
    };

    struct Alert
    {
        uint64_t timeMs = 0u;
        EAlertSeverity severity = EAlertSeverity::Warning;
        std::string metric;
        std::string name;
        std::string message;
    };

    /// @brief Parses the PC diagnostics text stream into state and histories.
    /// @details The model is platform independent. A caller can feed raw bytes
    /// with Feed; lines split on '\n' and a trailing '\r' is removed.
    class DiagnosticsModel
    {
    public:
        static constexpr size_t DEFAULT_MAX_ENTRIES = 5000u;
        static constexpr size_t MAX_PENDING_LINE_LENGTH = 512u;
        static constexpr uint64_t RESET_TIME_DROP_MS = 1000u;

        explicit DiagnosticsModel(
            size_t historyCapacity = History::DEFAULT_CAPACITY,
            size_t maxEntries = DEFAULT_MAX_ENTRIES,
            const Thresholds& thresholds = Thresholds{});

        void Feed(std::string_view bytes);
        void ProcessLine(std::string_view line);

        const std::map<std::string, std::string>& GetSystemFacts() const;
        /// @return The alert thresholds set when the model was created.
        const Thresholds& GetThresholds() const;
        const std::map<std::string, TaskState>& GetTasks() const;
        const std::map<std::string, QueueState>& GetQueues() const;
        const MemoryState& GetMemory() const;
        const std::optional<ApplicationStatus>& GetApplication() const;
        const std::vector<ApplicationStatus>& GetApplicationHistory() const;
        const std::vector<LogEntry>& GetLogs() const;
        const std::vector<Alert>& GetAlerts() const;
        const std::vector<std::string>& GetConsoleLines() const;
        const std::vector<std::string>& GetInvalidLines() const;
        uint64_t GetInvalidLineCount() const;
        uint64_t GetDiagnosticLineCount() const;
        uint64_t GetResetCount() const;
        uint64_t GetLastTimeMs() const;
        bool HasLastTimeMs() const;

    private:
        enum class EAlertLevel : uint8_t
        {
            Normal,
            Warning,
            Error
        };

        struct OpenText
        {
            uint64_t timeMs = 0u;
            std::string context;
            M30::Types::ELogLevel level = M30::Types::ELogLevel::Info;
            uint32_t totalLength = 0u;
            std::string text;
        };

        TaskState& GetOrCreateTask(const std::string& context);
        QueueState& GetOrCreateQueue(const std::string& queueName);

        void ProcessValidLine(const ParsedDiagnosticsLine& line);
        void HandleText(const ParsedDiagnosticsLine& line);
        void HandleTextContinuation(const ParsedDiagnosticsLine& line);
        void EmitLog(const OpenText& text);
        void HandleInfo(const ParsedDiagnosticsLine& line);
        void HandleStack(const ParsedDiagnosticsLine& line);
        void HandleMemory(const ParsedDiagnosticsLine& line);
        void HandleQueue(const ParsedDiagnosticsLine& line);
        void HandleApplication(const ParsedDiagnosticsLine& line);
        void UpdateStackPercent(TaskState& task);
        void UpdateHeapPercent();
        void EvaluateStackAlert(
            const TaskState& task,
            const std::string& context,
            uint64_t timeMs);
        void EvaluateQueueAlert(
            const QueueState& queue,
            const std::string& queueName,
            uint64_t timeMs);
        void EvaluateHeapAlert(uint64_t timeMs);
        void UpdateAlertLevel(
            std::map<std::string, EAlertLevel>& levels,
            const std::string& key,
            EAlertLevel newLevel,
            uint64_t timeMs,
            const std::string& metric,
            const std::string& name,
            const std::string& warningMessage,
            const std::string& errorMessage);
        void AddAlert(
            EAlertSeverity severity,
            uint64_t timeMs,
            const std::string& metric,
            const std::string& name,
            const std::string& message);
        void HandleReset(uint64_t firstTimeMs);

        template <typename T>
        void AppendBounded(std::vector<T>& entries, T entry)
        {
            entries.push_back(std::move(entry));
            while (entries.size() > _maxEntries)
            {
                entries.erase(entries.begin());
            }
        }

        size_t _historyCapacity;
        size_t _maxEntries;
        Thresholds _thresholds;

        std::map<std::string, std::string> _systemFacts;
        std::map<std::string, TaskState> _tasks;
        std::map<std::string, QueueState> _queues;
        MemoryState _memory;
        std::optional<ApplicationStatus> _application;
        std::vector<ApplicationStatus> _applicationHistory;
        std::vector<LogEntry> _logs;
        std::vector<Alert> _alerts;
        std::vector<std::string> _consoleLines;
        std::vector<std::string> _invalidLines;

        std::optional<OpenText> _openText;
        std::map<std::string, EAlertLevel> _stackAlertLevels;
        std::map<std::string, EAlertLevel> _queueAlertLevels;
        EAlertLevel _heapAlertLevel = EAlertLevel::Normal;

        std::string _pendingLine;
        bool _discardUntilNewline = false;
        bool _hasLastTimeMs = false;
        uint64_t _lastTimeMs = 0u;
        uint64_t _resetCount = 0u;
        uint64_t _diagnosticLineCount = 0u;
        uint64_t _invalidLineCount = 0u;
    };
}
