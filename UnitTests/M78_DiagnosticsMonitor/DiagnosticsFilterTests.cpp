// @file DiagnosticsFilterTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M78_DiagnosticsMonitor/DiagnosticsFilter.hpp"

namespace
{
    using M78::Alert;
    using M78::DiagnosticsFilter;
    using M78::EAlertSeverity;
    using M78::LogEntry;

    LogEntry MakeLog(
        M30::Types::ELogLevel level,
        const char* context,
        const char* text)
    {
        LogEntry log;
        log.level = level;
        log.context = context;
        log.text = text;
        return log;
    }

    Alert MakeAlert(EAlertSeverity severity, const char* name, const char* message)
    {
        Alert alert;
        alert.severity = severity;
        alert.name = name;
        alert.message = message;
        return alert;
    }
}

TEST(M78DiagnosticsFilter, EmptyFilterMatchesEverything)
{
    const DiagnosticsFilter filter;
    CHECK(!filter.IsActive());
    CHECK(filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Debug, "DIAG", "text")));
    CHECK(filter.MatchesAlert(MakeAlert(
        EAlertSeverity::Warning, "I2C", "warn")));
}

TEST(M78DiagnosticsFilter, MinimumLevelFiltersLogsAndAlerts)
{
    DiagnosticsFilter filter;
    filter.minimumLevel = DiagnosticsFilter::EMinimumLevel::Warning;
    CHECK(filter.IsActive());
    CHECK(!filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Debug, "DIAG", "debug")));
    CHECK(!filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Info, "DIAG", "info")));
    CHECK(filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Warning, "DIAG", "warn")));
    CHECK(filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Error, "DIAG", "error")));
    CHECK(filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Critical, "DIAG", "crit")));
    CHECK(filter.MatchesAlert(MakeAlert(
        EAlertSeverity::Warning, "I2C", "stack warning")));
    CHECK(filter.MatchesAlert(MakeAlert(
        EAlertSeverity::Error, "I2C", "stack error")));

    filter.minimumLevel = DiagnosticsFilter::EMinimumLevel::Error;
    CHECK(!filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Warning, "DIAG", "warn")));
    CHECK(filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Error, "DIAG", "error")));
    CHECK(!filter.MatchesAlert(MakeAlert(
        EAlertSeverity::Warning, "I2C", "stack warning")));
    CHECK(filter.MatchesAlert(MakeAlert(
        EAlertSeverity::Error, "I2C", "stack error")));

    filter.minimumLevel = DiagnosticsFilter::EMinimumLevel::Critical;
    CHECK(!filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Error, "DIAG", "error")));
    CHECK(filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Critical, "DIAG", "crit")));
    CHECK(!filter.MatchesAlert(MakeAlert(
        EAlertSeverity::Error, "I2C", "stack error")));
}

TEST(M78DiagnosticsFilter, SourceAndTextMatchIgnoreCase)
{
    DiagnosticsFilter filter;
    filter.source = "i2c";
    CHECK(!filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Info, "DIAG", "i2c text")));
    CHECK(filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Info, "I2C", "other")));
    CHECK(!filter.MatchesAlert(MakeAlert(
        EAlertSeverity::Warning, "DIAG", "i2c problem")));
    CHECK(filter.MatchesAlert(MakeAlert(
        EAlertSeverity::Warning, "I2C", "problem")));

    filter.source.clear();
    filter.text = "TIMEOUT";
    CHECK(filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Error, "DIAG", "heartbeat timeout")));
    CHECK(!filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Error, "DIAG", "other")));
    CHECK(filter.MatchesAlert(MakeAlert(
        EAlertSeverity::Warning, "I2C", "Task Timeout detected")));
    CHECK(!filter.MatchesAlert(MakeAlert(
        EAlertSeverity::Warning, "I2C", "other")));
}

TEST(M78DiagnosticsFilter, AllFiltersMustMatchTogether)
{
    DiagnosticsFilter filter;
    filter.minimumLevel = DiagnosticsFilter::EMinimumLevel::Warning;
    filter.source = "i2c";
    filter.text = "stack";
    CHECK(filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Warning, "I2C", "Stack is high")));
    CHECK(!filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Info, "I2C", "Stack is high")));
    CHECK(!filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Warning, "DIAG", "Stack is high")));
    CHECK(!filter.MatchesLog(MakeLog(
        M30::Types::ELogLevel::Warning, "I2C", "other")));
    CHECK(filter.MatchesAlert(MakeAlert(
        EAlertSeverity::Error, "I2C", "Stack usage high")));
    CHECK(!filter.MatchesAlert(MakeAlert(
        EAlertSeverity::Warning, "DIAG", "Stack usage high")));
}
