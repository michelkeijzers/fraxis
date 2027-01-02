// @file TestSupport.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <gtest/gtest.h>
#include "../../../main/M20_Applications/Applications/Send.hpp"
#include "../../../main/M20_Applications/ApplicationsManager.hpp"
#include "../../../main/M20_Applications/Queues/I2cOutputQueueWriter.hpp"
#include "../../../main/M20_Applications/Queues/LedStripsQueueWriter.hpp"
#include "../../../main/M20_Applications/Queues/PassiveBuzzerQueueWriter.hpp"
#include "../../../main/M20_Applications/Queues/QueueWriters.hpp"
#include "../../../main/M20_Applications/Queues/SevenSegmentsDisplaysQueueWriter.hpp"
#include "../../../main/M20_Applications/Queues/SpiOutputQueueWriter.hpp"
#include "../../../main/M20_Applications/Games/HighscoresRepository.hpp"
#include "../../../main/M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../../main/M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../../main/M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../../main/M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../../main/M30_Messages/Spi/SpiOutputQueue.hpp"
#include "../../../main/M80_Services/NvsService/INvsService.hpp"
#include "../../../main/M80_Services/RandomService/IRandomService.hpp"
#include "../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../M90_Utilities/TestDoubles.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace M20::UnitTests
{
    /// @brief RTOS queue test double that records sent items and can return
    /// queued received items.
    template <typename TMessage>
    class RecordingRtosQueue final : public M81::RtosQueue::IRtosQueue
    {
    public:
        bool Send(const void* itemToQueue, uint32_t /*msToWait*/) override
        {
            ++sendCalls;
            if (!sendResult)
            {
                return false;
            }
            if (itemToQueue != nullptr)
            {
                alignas(TMessage) std::array<uint8_t, sizeof(TMessage)> storage{};
                std::memcpy(storage.data(), itemToQueue, sizeof(TMessage));
                sent.push_back(
                    *reinterpret_cast<const TMessage*>(storage.data()));
            }
            return true;
        }

        bool Receive(void* item, uint32_t /*msToWait*/) override
        {
            ++receiveCalls;
            if (received.empty() || item == nullptr)
            {
                return false;
            }
            std::memcpy(item, &received.front(), sizeof(TMessage));
            received.erase(received.begin());
            return true;
        }

        bool Peek(void* item, uint32_t /*ticksToWait*/) override
        {
            if (received.empty() || item == nullptr)
            {
                return false;
            }
            std::memcpy(item, &received.front(), sizeof(TMessage));
            return true;
        }

        [[nodiscard]] uint32_t MessagesWaiting() const override
        {
            return static_cast<uint32_t>(received.size());
        }

        [[nodiscard]] uint32_t SpacesAvailable() const override
        {
            return 0;
        }

        void PushReceived(const TMessage& message)
        {
            received.push_back(message);
        }

        void Clear()
        {
            sent.clear();
            received.clear();
            sendCalls = 0;
            receiveCalls = 0;
        }

        std::vector<TMessage> sent;
        std::vector<TMessage> received;
        int sendCalls = 0;
        int receiveCalls = 0;
        bool sendResult = true;
    };

    class TestRandomService final : public M80::RandomService::IRandomService
    {
    public:
        uint32_t GetRandom() override { return 0; }

        uint8_t GetNext8() override { return 0; }

        uint16_t GetNext16() override { return 0; }

        uint32_t GetNext() override { return 0; }

        uint32_t GetNext(uint32_t max) override { return max; }

        uint32_t GetNextBetween(uint32_t min, uint32_t /*max*/) override
        {
            return min;
        }
    };

    /// @brief In-memory NVS service test double.
    class MockNvsService final : public M80::NvsService::INvsService
    {
    public:
        esp_err_t Initialize() override
        {
            ++initializeCalls;
            return ESP_OK;
        }

        void SetPartition(std::string_view partition) override
        {
            currentPartition = std::string(partition);
        }

        void SetNamespace(std::string_view namespaceName) override
        {
            currentNamespace = std::string(namespaceName);
            namespaces.push_back(currentNamespace);
        }

        esp_err_t ReadString(
            std::string_view key,
            std::string& value) override
        {
            if (readError != ESP_OK)
            {
                value.clear();
                return readError;
            }
            const auto it = stringValues.find(std::string(key));
            if (it == stringValues.end())
            {
                value.clear();
                return ESP_ERR_NVS_NOT_FOUND;
            }
            value = it->second;
            return ESP_OK;
        }

        esp_err_t WriteString(
            std::string_view key,
            std::string_view value) override
        {
            ++writeStringCalls;
            if (writeError != ESP_OK)
            {
                return writeError;
            }
            stringValues[std::string(key)] = std::string(value);
            return ESP_OK;
        }

        esp_err_t ReadUint8(
            std::string_view key,
            uint8_t& value) override
        {
            if (readError != ESP_OK)
            {
                return readError;
            }
            const auto it = uint8Values.find(std::string(key));
            if (it == uint8Values.end())
            {
                return ESP_ERR_NVS_NOT_FOUND;
            }
            value = it->second;
            return ESP_OK;
        }

        esp_err_t WriteUint8(
            std::string_view key,
            uint8_t value) override
        {
            ++writeUint8Calls;
            if (writeError != ESP_OK)
            {
                return writeError;
            }
            uint8Values[std::string(key)] = value;
            return ESP_OK;
        }

        esp_err_t ReadUint16(
            std::string_view key,
            uint16_t& value) override
        {
            if (readError != ESP_OK)
            {
                return readError;
            }
            const auto it = uint16Values.find(std::string(key));
            if (it == uint16Values.end())
            {
                return ESP_ERR_NVS_NOT_FOUND;
            }
            value = it->second;
            return ESP_OK;
        }

        esp_err_t WriteUint16(
            std::string_view key,
            uint16_t value) override
        {
            ++writeUint16Calls;
            if (writeError != ESP_OK)
            {
                return writeError;
            }
            uint16Values[std::string(key)] = value;
            return ESP_OK;
        }

        esp_err_t ReadUint32(
            std::string_view key,
            uint32_t& value) override
        {
            if (readError != ESP_OK)
            {
                return readError;
            }
            const auto it = uint32Values.find(std::string(key));
            if (it == uint32Values.end())
            {
                return ESP_ERR_NVS_NOT_FOUND;
            }
            value = it->second;
            return ESP_OK;
        }

        esp_err_t WriteUint32(
            std::string_view key,
            uint32_t value) override
        {
            ++writeUint32Calls;
            if (writeError != ESP_OK)
            {
                return writeError;
            }
            uint32Values[std::string(key)] = value;
            return ESP_OK;
        }

        esp_err_t ReadBlob(
            std::string_view key,
            uint8_t* data,
            size_t& length) override
        {
            ++readBlobCalls;
            if (readError != ESP_OK)
            {
                return readError;
            }
            const auto it = blobValues.find(std::string(key));
            if (it == blobValues.end())
            {
                length = 0;
                return ESP_ERR_NVS_NOT_FOUND;
            }
            if (length < it->second.size())
            {
                length = it->second.size();
                return ESP_ERR_NVS_INVALID_LENGTH;
            }
            std::memcpy(data, it->second.data(), it->second.size());
            length = it->second.size();
            return ESP_OK;
        }

        esp_err_t WriteBlob(
            std::string_view key,
            const uint8_t* /*data*/,
            size_t length) override
        {
            ++writeBlobCalls;
            writtenBlobKeys.push_back(std::string(key));
            writtenBlobLengths.push_back(length);
            if (writeError != ESP_OK)
            {
                return writeError;
            }
            return ESP_OK;
        }

        esp_err_t EraseKey(std::string_view key) override
        {
            uint8Values.erase(std::string(key));
            uint16Values.erase(std::string(key));
            uint32Values.erase(std::string(key));
            blobValues.erase(std::string(key));
            stringValues.erase(std::string(key));
            return ESP_OK;
        }

        esp_err_t EraseNamespace() override
        {
            uint8Values.clear();
            uint16Values.clear();
            uint32Values.clear();
            blobValues.clear();
            stringValues.clear();
            return ESP_OK;
        }

        esp_err_t Close() override
        {
            ++closeCalls;
            return ESP_OK;
        }

        bool GetStats(M80::NvsService::NvsStats &) override { return false; }

        esp_err_t CommitAndClose() override
        {
            ++commitAndCloseCalls;
            return commitAndCloseError;
        }

        template <typename T, size_t N>
        static std::vector<uint8_t> ToBytes(
            const std::array<T, N>& values)
        {
            std::vector<uint8_t> bytes(sizeof(values));
            std::memcpy(bytes.data(), values.data(), sizeof(values));
            return bytes;
        }

        std::string currentPartition;
        std::string currentNamespace;
        std::vector<std::string> namespaces;
        std::map<std::string, std::string> stringValues;
        std::map<std::string, uint8_t> uint8Values;
        std::map<std::string, uint16_t> uint16Values;
        std::map<std::string, uint32_t> uint32Values;
        std::map<std::string, std::vector<uint8_t>> blobValues;
        std::vector<std::string> writtenBlobKeys;
        std::vector<size_t> writtenBlobLengths;
        int initializeCalls = 0;
        int writeStringCalls = 0;
        int writeUint8Calls = 0;
        int writeUint16Calls = 0;
        int writeUint32Calls = 0;
        int readBlobCalls = 0;
        int writeBlobCalls = 0;
        int closeCalls = 0;
        int commitAndCloseCalls = 0;
        esp_err_t readError = ESP_OK;
        esp_err_t writeError = ESP_OK;
        esp_err_t commitAndCloseError = ESP_OK;
    };

    /// @brief Returns an ApplicationsManager reference for constructors that
    /// only store the reference. The object is never constructed or used.
    inline M20::ApplicationsManager& UnusedApplicationsManager()
    {
        alignas(M20::ApplicationsManager)
            static std::array<std::byte,
                sizeof(M20::ApplicationsManager)> storage{};
        return *reinterpret_cast<M20::ApplicationsManager*>(storage.data());
    }

    /// @brief Builds Send with all queue writers backed by recording queues.
    struct SendFixture
    {
        SendFixture()
        :
            strings(assertion),
            i2cOutputQueue(i2cOutputMessages),
            ledStripsQueue(ledStripsMessages),
            passiveBuzzerQueue(passiveBuzzerMessages),
            sevenSegmentsQueue(sevenSegmentsMessages),
            spiOutputQueue(spiOutputMessages),
            i2cOutputWriter(assertion, log, strings, i2cOutputQueue),
            ledStripsWriter(assertion, log, strings, ledStripsQueue),
            sevenSegmentsWriter(assertion, log, strings, sevenSegmentsQueue),
            spiOutputWriter(assertion, log, strings, spiOutputQueue),
            passiveBuzzerWriter(
                assertion, log, strings, passiveBuzzerQueue,
                UnusedApplicationsManager()),
            highscoresRepository(spiOutputWriter),
            queueWriters(
                i2cOutputWriter,
                ledStripsWriter,
                passiveBuzzerWriter,
                sevenSegmentsWriter,
                spiOutputWriter),
            send(assertion)
        {
            send.SetQueueWriters(queueWriters);
        }

        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities strings;
        TestRandomService randomService;

        RecordingRtosQueue<M30::I2c::I2cOutputQueue::Message> i2cOutputMessages;
        RecordingRtosQueue<M30::LedStrips::LedStripsQueue::Message> ledStripsMessages;
        RecordingRtosQueue<M30::PassiveBuzzer::PassiveBuzzerQueue::Message> passiveBuzzerMessages;
        RecordingRtosQueue<M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message> sevenSegmentsMessages;
        RecordingRtosQueue<M30::Spi::SpiOutputQueue::Message> spiOutputMessages;

        M30::I2c::I2cOutputQueue i2cOutputQueue;
        M30::LedStrips::LedStripsQueue ledStripsQueue;
        M30::PassiveBuzzer::PassiveBuzzerQueue passiveBuzzerQueue;
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue sevenSegmentsQueue;
        M30::Spi::SpiOutputQueue spiOutputQueue;

        M20::Queues::I2cOutputQueueWriter i2cOutputWriter;
        M20::Queues::LedStripsQueueWriter ledStripsWriter;
        M20::Queues::SevenSegmentsDisplaysQueueWriter sevenSegmentsWriter;
        M20::Queues::SpiOutputQueueWriter spiOutputWriter;
        M20::Queues::PassiveBuzzerQueueWriter passiveBuzzerWriter;

        M20::Games::HighscoresRepository highscoresRepository;

        M20::Queues::QueueWriters queueWriters;
        M20::Applications::Send send;
    };

    /// @brief Assert test double whose Fail throws instead of aborting, so
    /// failure paths can be tested.
    class ThrowingAssert : public M90::UnitTests::TestAssert
    {
    public:
        [[noreturn]] void Fail(
            M30::Types::ETaskId /*taskId*/,
            std::string_view message,
            std::source_location /*sourceLocation*/) override
        {
            ++failCalls;
            throw std::runtime_error(std::string(message));
        }
    };
}
