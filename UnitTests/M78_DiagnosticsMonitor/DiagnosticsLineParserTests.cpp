// @file DiagnosticsLineParserTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "DiagnosticsTestHelpers.hpp"
#include "M78_DiagnosticsMonitor/DiagnosticsLineParser.hpp"

#include <cstdint>
#include <string>
#include <string_view>

namespace
{
    using M78::DiagnosticsLineParser;
    using M78::EDiagnosticsLineKind;
    using M78::EDiagnosticsParseError;
    using M78::ParsedDiagnosticsLine;

    ParsedDiagnosticsLine ParseBody(std::string_view body)
    {
        return DiagnosticsLineParser::ParseLine(
            diagnostics_test::MakeLine(body));
    }

    void CheckInvalidBody(
        std::string_view body,
        EDiagnosticsParseError expectedError)
    {
        const ParsedDiagnosticsLine line = ParseBody(body);
        CHECK(line.kind == EDiagnosticsLineKind::Invalid);
        CHECK(line.error == expectedError);
    }

    TEST(M78DiagnosticsLineParser, ComputesDocumentedCrc)
    {
        CHECK_EQ(
            static_cast<int>(DiagnosticsLineParser::ComputeCrc(
                "#Y|SYS|0|chip=ESP32-S3")),
            0x02);
    }

    TEST(M78DiagnosticsLineParser, ParsesTextLine)
    {
        const ParsedDiagnosticsLine line = ParseBody(
            "#T|DIAG|1234|E|25|I2cTask heartbeat timeout");

        CHECK(line.kind == EDiagnosticsLineKind::Text);
        CHECK(line.error == EDiagnosticsParseError::None);
        CHECK(line.context == "DIAG");
        CHECK_EQ(line.timeMs, 1234u);
        CHECK(line.logLevel == M30::Types::ELogLevel::Error);
        CHECK_EQ(line.totalLength, 25u);
        CHECK(line.text == "I2cTask heartbeat timeout");
    }

    TEST(M78DiagnosticsLineParser, ParsesTextLineWithPipesAndEmptyText)
    {
        const ParsedDiagnosticsLine withPipes =
            ParseBody("#T|APP|77|W|9|a | b | c");
        CHECK(withPipes.kind == EDiagnosticsLineKind::Text);
        CHECK(withPipes.context == "APP");
        CHECK_EQ(withPipes.timeMs, 77u);
        CHECK(withPipes.logLevel == M30::Types::ELogLevel::Warning);
        CHECK_EQ(withPipes.totalLength, 9u);
        CHECK(withPipes.text == "a | b | c");

        const ParsedDiagnosticsLine emptyText =
            ParseBody("#T|SYS|0|I|0|");
        CHECK(emptyText.kind == EDiagnosticsLineKind::Text);
        CHECK_EQ(emptyText.totalLength, 0u);
        CHECK(emptyText.text.empty());
    }

    TEST(M78DiagnosticsLineParser, ParsesTextLineWithStarInText)
    {
        const ParsedDiagnosticsLine line = ParseBody("#T|SYS|5|I|3|a*b");

        CHECK(line.kind == EDiagnosticsLineKind::Text);
        CHECK_EQ(line.timeMs, 5u);
        CHECK_EQ(line.totalLength, 3u);
        CHECK(line.text == "a*b");
    }

    TEST(M78DiagnosticsLineParser, ParsesTextContinuationLine)
    {
        const ParsedDiagnosticsLine line =
            ParseBody("#U|DIAG|1234|continued text");

        CHECK(line.kind == EDiagnosticsLineKind::TextContinuation);
        CHECK(line.context == "DIAG");
        CHECK_EQ(line.timeMs, 1234u);
        CHECK(line.text == "continued text");
    }

    TEST(M78DiagnosticsLineParser, ParsesStackMemoryQueueAppAndInfoLines)
    {
        const ParsedDiagnosticsLine stack =
            ParseBody("#K|I2C|1234|1536");
        CHECK(stack.kind == EDiagnosticsLineKind::Stack);
        CHECK(stack.context == "I2C");
        CHECK_EQ(stack.timeMs, 1234u);
        CHECK_EQ(stack.freeBytes, 1536u);

        const ParsedDiagnosticsLine memory =
            ParseBody("#M|SYS|1234|123456|98765|65536");
        CHECK(memory.kind == EDiagnosticsLineKind::Memory);
        CHECK(memory.context == "SYS");
        CHECK_EQ(memory.timeMs, 1234u);
        CHECK_EQ(memory.heapFree, 123456u);
        CHECK_EQ(memory.heapMinFree, 98765u);
        CHECK_EQ(memory.largestFreeBlock, 65536u);

        const ParsedDiagnosticsLine queue =
            ParseBody("#Q|DIAG|1234|DIAG|3|64|2");
        CHECK(queue.kind == EDiagnosticsLineKind::Queue);
        CHECK(queue.context == "DIAG");
        CHECK(queue.queueName == "DIAG");
        CHECK_EQ(queue.filled, 3u);
        CHECK_EQ(queue.capacity, 64u);
        CHECK_EQ(queue.dropped, 2u);

        const ParsedDiagnosticsLine app =
            ParseBody("#S|APP|1234|Pong|Running|5600");
        CHECK(app.kind == EDiagnosticsLineKind::Application);
        CHECK(app.context == "APP");
        CHECK(app.appName == "Pong");
        CHECK(app.appState == M30::Types::EApplicationState::Running);
        CHECK_EQ(app.timeInStateMs, 5600u);

        const ParsedDiagnosticsLine paused =
            ParseBody("#S|APP|1234|Pong|Paused|0");
        CHECK(paused.kind == EDiagnosticsLineKind::Application);
        CHECK(paused.appState == M30::Types::EApplicationState::Paused);

        const ParsedDiagnosticsLine info =
            ParseBody("#Y|SYS|0|chip=ESP32-S3");
        CHECK(info.kind == EDiagnosticsLineKind::Info);
        CHECK(info.context == "SYS");
        CHECK_EQ(info.timeMs, 0u);
        CHECK(info.infoKey == "chip");
        CHECK(info.infoValue == "ESP32-S3");
    }

    TEST(M78DiagnosticsLineParser, ParsesInfoValueWithEqualsAndPipes)
    {
        const ParsedDiagnosticsLine line =
            ParseBody("#Y|SYS|12|key=a=b | c");

        CHECK(line.kind == EDiagnosticsLineKind::Info);
        CHECK(line.infoKey == "key");
        CHECK(line.infoValue == "a=b | c");
    }

    TEST(M78DiagnosticsLineParser, AcceptsTrailingCrLfAndLowercaseCrc)
    {
        const std::string withCrLf =
            diagnostics_test::MakeLine("#K|I2C|1234|1536") + "\r\n";
        const ParsedDiagnosticsLine parsed =
            DiagnosticsLineParser::ParseLine(withCrLf);
        CHECK(parsed.kind == EDiagnosticsLineKind::Stack);
        CHECK_EQ(parsed.timeMs, 1234u);
        CHECK_EQ(parsed.freeBytes, 1536u);

        std::string lowercase =
            diagnostics_test::MakeLine("#K|I2C|1234|1536");
        for (size_t index = lowercase.size() - 2u;
            index < lowercase.size(); ++index)
        {
            if ((lowercase[index] >= 'A') && (lowercase[index] <= 'F'))
            {
                lowercase[index] = static_cast<char>(
                    lowercase[index] - 'A' + 'a');
            }
        }
        const ParsedDiagnosticsLine parsedLower =
            DiagnosticsLineParser::ParseLine(lowercase);
        CHECK(parsedLower.kind == EDiagnosticsLineKind::Stack);
        CHECK_EQ(parsedLower.freeBytes, 1536u);
    }

    TEST(M78DiagnosticsLineParser, ClassifiesEmptyAndConsoleLines)
    {
        CHECK(DiagnosticsLineParser::ParseLine("").kind ==
            EDiagnosticsLineKind::Empty);
        CHECK(DiagnosticsLineParser::ParseLine("\r").kind ==
            EDiagnosticsLineKind::Empty);

        const ParsedDiagnosticsLine console =
            DiagnosticsLineParser::ParseLine(
                "I (1234) diag: heap check failed");
        CHECK(console.kind == EDiagnosticsLineKind::Console);
        CHECK(console.error == EDiagnosticsParseError::None);
    }

    TEST(M78DiagnosticsLineParser, RejectsBadCrcAndUnknownType)
    {
        std::string line = diagnostics_test::MakeLine("#K|I2C|1234|1536");
        line.back() = (line.back() == '0') ? '1' : '0';
        const ParsedDiagnosticsLine badCrc =
            DiagnosticsLineParser::ParseLine(line);
        CHECK(badCrc.kind == EDiagnosticsLineKind::Invalid);
        CHECK(badCrc.error == EDiagnosticsParseError::BadCrc);

        CheckInvalidBody("#P|SYS|0|x", EDiagnosticsParseError::UnknownType);
    }

    TEST(M78DiagnosticsLineParser, RejectsMalformedFrames)
    {
        const ParsedDiagnosticsLine hashOnly =
            DiagnosticsLineParser::ParseLine("#");
        CHECK(hashOnly.kind == EDiagnosticsLineKind::Invalid);
        CHECK(hashOnly.error == EDiagnosticsParseError::BadFormat);

        const ParsedDiagnosticsLine noCrc =
            DiagnosticsLineParser::ParseLine("#K|I2C|100|1024");
        CHECK(noCrc.kind == EDiagnosticsLineKind::Invalid);
        CHECK(noCrc.error == EDiagnosticsParseError::BadFormat);
        CheckInvalidBody(
            "#K|I2|100|1024", EDiagnosticsParseError::BadFormat);
        CheckInvalidBody(
            "#K|I2C|0100|1024", EDiagnosticsParseError::BadNumber);
        CheckInvalidBody(
            "#K|I2C|100|", EDiagnosticsParseError::BadNumber);
        CheckInvalidBody(
            "#K|I2C|100|4294967296", EDiagnosticsParseError::OutOfRange);
        CheckInvalidBody(
            "#K|I2C|12345678901|1", EDiagnosticsParseError::OutOfRange);
        CheckInvalidBody(
            "#M|SYS|100|1|2", EDiagnosticsParseError::BadFormat);
        CheckInvalidBody(
            "#Q|DIAG|100|DIAG|1|2|3|4", EDiagnosticsParseError::BadFormat);
        CheckInvalidBody(
            "#Q|DIAG|100|TOOLONG|1|2|0", EDiagnosticsParseError::BadFormat);
        CheckInvalidBody(
            "#S|APP|1234|Pong|Bogus|5600",
            EDiagnosticsParseError::BadFormat);
        CheckInvalidBody(
            "#Y|SYS|0|novalue", EDiagnosticsParseError::BadFormat);
        CheckInvalidBody(
            "#Y|SYS|0|=value", EDiagnosticsParseError::BadFormat);
        CheckInvalidBody(
            "#U|DIAG|1234|", EDiagnosticsParseError::BadFormat);
        CheckInvalidBody(
            "#T|DIAG|1234|E|25|short", EDiagnosticsParseError::BadFormat);
        CheckInvalidBody(
            "#T|SYS|0|I|255|" + std::string(64u, 'A'),
            EDiagnosticsParseError::OutOfRange);
    }

    TEST(M78DiagnosticsLineParser, RejectsNonPrintableCharacters)
    {
        std::string body = "#K|I2C|100|";
        body.push_back(static_cast<char>(0x01));
        const std::string line = diagnostics_test::MakeLine(body);
        const ParsedDiagnosticsLine parsed =
            DiagnosticsLineParser::ParseLine(line);

        CHECK(parsed.kind == EDiagnosticsLineKind::Invalid);
        CHECK(parsed.error == EDiagnosticsParseError::BadFormat);
    }
}
