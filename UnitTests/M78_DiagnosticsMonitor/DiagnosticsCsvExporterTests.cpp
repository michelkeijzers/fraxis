// @file DiagnosticsCsvExporterTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "DiagnosticsTestHelpers.hpp"
#include "M78_DiagnosticsMonitor/DiagnosticsCsvExporter.hpp"
#include "M78_DiagnosticsMonitor/DiagnosticsModel.hpp"

#include <string>
#include <string_view>

namespace
{
    using M78::DiagnosticsCsvExporter;
    using M78::DiagnosticsModel;

    void FeedBody(DiagnosticsModel& model, std::string_view body)
    {
        model.Feed(diagnostics_test::MakeLine(body) + "\n");
    }
}

TEST(M78DiagnosticsCsvExporter, ExportsFactsHistoriesLogsAndAlerts)
{
    DiagnosticsModel model;
    FeedBody(model, "#Y|SYS|0|chip=ESP32-S3");
    FeedBody(model, "#Y|SYS|0|heapTotal=200000");
    FeedBody(model, "#Y|I2C|0|priority=3");
    FeedBody(model, "#Y|I2C|0|core=1");
    FeedBody(model, "#Y|I2C|0|stackTotal=4096");
    FeedBody(model, "#K|I2C|1000|1024");
    FeedBody(model, "#Y|DIAG|0|queue=DIAG,64");
    FeedBody(model, "#Q|DIAG|1000|DIAG|16|64|0");
    FeedBody(model, "#M|SYS|1000|100000|90000|50000");
    FeedBody(model, "#S|APP|1000|Pong|Running|100");
    FeedBody(model, "#T|DIAG|1000|W|14|warn, \"quoted\"");

    const std::string csv = DiagnosticsCsvExporter::Export(model);

    CHECK(csv.rfind(
        "category,timeMs,name,metric,value,unit,level,text\r\n", 0u) == 0u);
    CHECK(csv.find("system,,chip,,,,,ESP32-S3\r\n") != std::string::npos);
    CHECK(csv.find("task,,I2C,stackTotal,4096,B,,\r\n") !=
        std::string::npos);
    CHECK(csv.find("taskStack,1000,I2C,stackUsagePercent,75.000,%,,\r\n") !=
        std::string::npos);
    CHECK(csv.find("queue,1000,DIAG,fillPercent,25.000,%,,\r\n") !=
        std::string::npos);
    CHECK(csv.find("queueFill,1000,DIAG,fillPercent,25.000,%,,\r\n") !=
        std::string::npos);
    CHECK(csv.find("memory,1000,SYS,heapUsagePercent,50.000,%,,\r\n") !=
        std::string::npos);
    CHECK(csv.find("application,1000,Pong,state,,,,Running\r\n") !=
        std::string::npos);
    CHECK(csv.find(
        "log,1000,DIAG,,,,Warn,\"warn, \"\"quoted\"\"\"\r\n") !=
        std::string::npos);
    CHECK(csv.find(
        "alert,1000,DIAG,log,,,Warning,\"warn, \"\"quoted\"\"\"\r\n") !=
        std::string::npos);
}

TEST(M78DiagnosticsCsvExporter, EmptyModelExportsOnlyHeader)
{
    DiagnosticsModel model;
    CHECK(DiagnosticsCsvExporter::Export(model) ==
        "category,timeMs,name,metric,value,unit,level,text\r\n");
}
