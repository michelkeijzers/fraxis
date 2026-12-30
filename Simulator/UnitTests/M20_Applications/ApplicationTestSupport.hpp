// @file ApplicationTestSupport.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <gtest/gtest.h>
#include "../../../main/M20_Applications/ApplicationsManager.hpp"
#include "../../../main/M20_Applications/Applications/ApplicationIds.hpp"
#include "../../../main/M20_Applications/Applications/Send.hpp"
#include "../../../main/M20_Applications/IApplicationCommands.hpp"
#include "../../../main/M20_Applications/Nvs/NvsSettings.hpp"
#include "../../../main/M20_Applications/Queues/I2cOutputQueueWriter.hpp"
#include "../../../main/M20_Applications/Queues/LedStripsQueueWriter.hpp"
#include "../../../main/M20_Applications/Queues/PassiveBuzzerQueueWriter.hpp"
#include "../../../main/M20_Applications/Queues/QueueWriters.hpp"
#include "../../../main/M20_Applications/Queues/SevenSegmentsDisplaysQueueWriter.hpp"
#include "../../../main/M20_Applications/Queues/SpiOutputQueueWriter.hpp"
#include "../../../main/M27_Menu/MenuApplication.hpp"
#include "../../../main/M27_Menu/Renderer/IRenderer.hpp"
#include "../../../main/M27_Menu/States/States.hpp"
#include "../../../main/M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../../main/M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../../main/M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../../main/M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../../main/M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../../main/M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelConstants.hpp"
#include "../../../main/M80_Services/NvsService/INvsService.hpp"
#include "../../../main/M80_Services/RandomService/IRandomService.hpp"
#include "../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../main/M90_Utilities/Math/IMathUtilities.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../main/M90_Utilities/Time/ITimeUtilities.hpp"
#include "../M90_Utilities/TestDoubles.hpp"

#include <array>
#include <chrono>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace M20::UnitTests
{
    /// @brief Captures messages sent to an RTOS queue.
    template <typename TMessage>
    class RecordingRtosQueue final : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void* itemToQueue, uint32_t /*msToWait*/) override
        {
            ++sendCalls;

            if (recordMessages)
            {
                messages.push_back(*static_cast<const TMessage*>(itemToQueue));
            }

            return true;
        }

        bool Receive(void* /*item*/, uint32_t /*msToWait*/) override
        {
            return false;
        }

        bool Peek(void* /*item*/, uint32_t /*ticksToWait*/) override
        {
            return false;
        }

        [[nodiscard]] uint32_t MessagesWaiting() const override
        {
            return static_cast<uint32_t>(messages.size());
        }

        [[nodiscard]] uint32_t SpacesAvailable() const override
        {
            return 0;
        }

        void Clear()
        {
            messages.clear();
            sendCalls = 0;
        }

        std::vector<TMessage> messages;
        uint32_t sendCalls = 0;
        bool recordMessages = true;
    };

    class TestRandomService final : public M80::RandomService::IRandomService
    {
    public:
        uint32_t GetRandom() override { return value; }

        uint8_t GetNext8() override { return static_cast<uint8_t>(value); }

        uint16_t GetNext16() override { return static_cast<uint16_t>(value); }

        uint32_t GetNext() override { return value; }

        uint32_t GetNext(uint32_t max) override
        {
            return (max == 0) ? 0 : (value % max);
        }

        uint32_t GetNextBetween(uint32_t min, uint32_t max) override
        {
            return (max <= min) ? min : (min + (value % ((max - min) + 1)));
        }

        uint32_t value = 0;
    };

    class TestNvsService final : public M80::NvsService::INvsService
    {
    public:
        esp_err_t Initialize() override { return ESP_OK; }

        void SetPartition(std::string_view /*partition*/) override {}

        void SetNamespace(std::string_view /*namespaceName*/) override {}

        esp_err_t ReadString(
            std::string_view /*key*/, std::string& /*value*/) override
        {
            return ESP_ERR_NVS_NOT_FOUND;
        }

        esp_err_t WriteString(
            std::string_view /*key*/, std::string_view /*value*/) override
        {
            return ESP_OK;
        }

        esp_err_t ReadUint8(
            std::string_view /*key*/, uint8_t& /*value*/) override
        {
            return ESP_ERR_NVS_NOT_FOUND;
        }

        esp_err_t WriteUint8(
            std::string_view /*key*/, uint8_t /*value*/) override
        {
            return ESP_OK;
        }

        esp_err_t ReadUint16(
            std::string_view /*key*/, uint16_t& /*value*/) override
        {
            return ESP_ERR_NVS_NOT_FOUND;
        }

        esp_err_t WriteUint16(
            std::string_view /*key*/, uint16_t /*value*/) override
        {
            return ESP_OK;
        }

        esp_err_t ReadUint32(
            std::string_view /*key*/, uint32_t& /*value*/) override
        {
            return ESP_ERR_NVS_NOT_FOUND;
        }

        esp_err_t WriteUint32(
            std::string_view /*key*/, uint32_t /*value*/) override
        {
            return ESP_OK;
        }

        esp_err_t ReadBlob(
            std::string_view /*key*/,
            uint8_t* /*data*/,
            size_t& /*length*/) override
        {
            return ESP_ERR_NVS_NOT_FOUND;
        }

        esp_err_t WriteBlob(
            std::string_view /*key*/,
            const uint8_t* /*data*/,
            size_t /*length*/) override
        {
            return ESP_OK;
        }

        esp_err_t EraseKey(std::string_view /*key*/) override
        {
            return ESP_OK;
        }

        esp_err_t EraseNamespace() override { return ESP_OK; }

        esp_err_t Close() override { return ESP_OK; }

        esp_err_t CommitAndClose() override { return ESP_OK; }
    };

    class TestMathUtilities final : public M90::Math::IMathUtilities
    {
    public:
        int Clamp(int value, int minValue, int maxValue) const override
        {
            if (value < minValue)
            {
                return minValue;
            }

            if (value > maxValue)
            {
                return maxValue;
            }

            return value;
        }
    };

    class TestTimeUtilities final : public M90::Time::ITimeUtilities
    {
    public:
        std::chrono::microseconds GetCurrentTimeInUs() const override
        {
            return now;
        }

        std::chrono::microseconds GetUsBetween(
            std::chrono::microseconds fromUs,
            std::chrono::microseconds toUs) const override
        {
            return toUs - fromUs;
        }

        std::chrono::microseconds GetUsSince(
            std::chrono::microseconds startUs) const override
        {
            return now - startUs;
        }

        std::chrono::microseconds FrequencyToIntervalUs(
            uint32_t frequencyInHz) const override
        {
            return (frequencyInHz == 0)
                ? std::chrono::microseconds(0)
                : std::chrono::microseconds(1'000'000 / frequencyInHz);
        }

        std::chrono::microseconds now{ 0 };
    };

    class TestApplicationCommands final : public M20::IApplicationCommands
    {
    public:
        M20::Applications::Application* GetActiveApplication() override
        {
            return nullptr;
        }

        [[nodiscard]] bool IsPaused() const override { return false; }

        void StartApplication(
            M20::Applications::EApplicationId /*applicationId*/) override
        {
        }

        void PauseApplication() override {}

        void ResumeApplication() override {}

        void StopApplication(
            M20::Applications::EApplicationId /*applicationId*/) override
        {
        }

        void SyncNvsSettings() override {}

        void SyncNvsApplicationsInfo() override {}
    };

    class TestRenderer final : public M27::Renderer::IRenderer
    {
    public:
        std::array<std::string, NUMBER_OF_LINES> Render() override
        {
            return currentResult;
        }

        [[nodiscard]] bool IsDirty() const override { return false; }

        [[nodiscard]] std::array<std::string, NUMBER_OF_LINES>
        GetCurrentResult() const override
        {
            return currentResult;
        }

        void RenderItems(
            std::span<const std::string_view> /*stringsToShow*/,
            uint16_t /*selectedIndex*/) override
        {
        }

        std::array<std::string, NUMBER_OF_LINES> currentResult{};
    };

    /// @brief Provides the full M20 application dependency tree with test
    /// doubles and recording queues.
    class ApplicationTestEnvironment
    {
    public:
        ApplicationTestEnvironment()
        :
            stringUtilities(assertion),
            send(assertion),
            nvsSettings(
                nvsService,
                assertion,
                log,
                i2cWriter,
                ledStripsWriter,
                sevenSegmentsWriter),
            states(
                [this]() -> M20::IApplicationCommands& { return commands; },
                nvsSettings,
                randomService,
                assertion,
                mathUtilities,
                timeUtilities),
            menuApplication(
                [] { return false; },
                send,
                renderer,
                states,
                randomService,
                stringUtilities),
            applicationsManager(
                send,
                nvsSettings,
                menuApplication,
                randomService,
                assertion,
                stringUtilities),
            passiveBuzzerWriter(
                assertion,
                log,
                stringUtilities,
                passiveBuzzerQueue,
                applicationsManager),
            queueWriters(
                i2cWriter,
                ledStripsWriter,
                passiveBuzzerWriter,
                sevenSegmentsWriter,
                spiWriter)
        {
            send.SetQueueWriters(queueWriters);
        }

        void ClearQueues()
        {
            i2cRtosQueue.Clear();
            ledStripsRtosQueue.Clear();
            passiveBuzzerRtosQueue.Clear();
            sevenSegmentsRtosQueue.Clear();
            spiRtosQueue.Clear();
        }

        void SetRecording(bool enabled)
        {
            i2cRtosQueue.recordMessages = enabled;
            ledStripsRtosQueue.recordMessages = enabled;
            passiveBuzzerRtosQueue.recordMessages = enabled;
            sevenSegmentsRtosQueue.recordMessages = enabled;
            spiRtosQueue.recordMessages = enabled;
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities;
        TestRandomService randomService;
        TestMathUtilities mathUtilities;
        TestTimeUtilities timeUtilities;
        TestApplicationCommands commands;
        TestRenderer renderer;
        TestNvsService nvsService;

        RecordingRtosQueue<M30::I2c::I2cOutputQueue::Message> i2cRtosQueue;
        RecordingRtosQueue<M30::LedStrips::LedStripsQueue::Message>
            ledStripsRtosQueue;
        RecordingRtosQueue<M30::PassiveBuzzer::PassiveBuzzerQueue::Message>
            passiveBuzzerRtosQueue;
        RecordingRtosQueue<
            M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message>
            sevenSegmentsRtosQueue;
        RecordingRtosQueue<M30::Spi::SpiOutputQueue::Message> spiRtosQueue;

        M30::I2c::I2cOutputQueue i2cOutputQueue{ i2cRtosQueue };
        M30::LedStrips::LedStripsQueue ledStripsQueue{ ledStripsRtosQueue };
        M30::PassiveBuzzer::PassiveBuzzerQueue passiveBuzzerQueue{
            passiveBuzzerRtosQueue
        };
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue
            sevenSegmentsQueue{ sevenSegmentsRtosQueue };
        M30::Spi::SpiOutputQueue spiOutputQueue{ spiRtosQueue };

        M20::Queues::I2cOutputQueueWriter i2cWriter{
            assertion, log, stringUtilities, i2cOutputQueue
        };
        M20::Queues::LedStripsQueueWriter ledStripsWriter{
            assertion, log, stringUtilities, ledStripsQueue
        };
        M20::Queues::SevenSegmentsDisplaysQueueWriter sevenSegmentsWriter{
            assertion, log, stringUtilities, sevenSegmentsQueue
        };
        M20::Queues::SpiOutputQueueWriter spiWriter{
            assertion, log, stringUtilities, spiOutputQueue
        };

        M20::Applications::Send send;
        M20::Nvs::NvsSettings nvsSettings;
        M27::States::States states;
        M27::MenuApplication menuApplication;
        M20::ApplicationsManager applicationsManager;
        M20::Queues::PassiveBuzzerQueueWriter passiveBuzzerWriter;
        M20::Queues::QueueWriters queueWriters;
    };

    inline std::string ExpectedDisplayLine(std::string_view name)
    {
        constexpr size_t width = M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH;
        std::string line(name);

        if (line.size() < width)
        {
            line.append(width - line.size(), ' ');
        }
        else
        {
            line.resize(width);
        }

        return line;
    }

    inline void ExpectDisplayNameLines(
        const ApplicationTestEnvironment& environment,
        std::string_view name,
        size_t firstLineIndex)
    {
        const auto& messages = environment.i2cRtosQueue.messages;

        if (messages.size() < firstLineIndex + 4)
        {
            ADD_FAILURE() << "Expected four LCD line messages";
            return;
        }

        for (uint8_t lineIndex = 0; lineIndex < 4; lineIndex++)
        {
            const auto& message = messages[firstLineIndex + lineIndex];
            EXPECT_EQ(
                message.type,
                M30::I2c::I2cOutputQueue::Message::EType::Lcd2004Line);
            EXPECT_EQ(message.lcd2004Line.number, lineIndex);
            EXPECT_EQ(
                std::string(message.lcd2004Line.content.data()),
                (lineIndex == 0)
                    ? ExpectedDisplayLine(name)
                    : ExpectedDisplayLine(""));
        }
    }
}
