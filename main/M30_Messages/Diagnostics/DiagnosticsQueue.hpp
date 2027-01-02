// @file DiagnosticsQueue.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../Types.hpp"
#include "../Queue.hpp"
#include <chrono>
#include <array>

namespace M81::RtosQueue
{
    class IRtosQueue;
}

namespace M30::Diagnostics
{
    class DiagnosticsQueue : public Queue
    {
    public:
        const static uint8_t MAX_LOG_ENTRY_TEXT_LENGTH = 255;

        /// @brief Buffer sizes include the end marker '\0'.
        const static uint8_t MAX_QUEUE_NAME_LENGTH = 5;

        const static uint8_t MAX_APP_NAME_LENGTH = 8;

        const static uint8_t MAX_INFO_KEY_LENGTH = 16;

        const static uint8_t MAX_INFO_VALUE_LENGTH = 65;

        DiagnosticsQueue(
            M81::RtosQueue::IRtosQueue& rtosQueue);

        DiagnosticsQueue(
            const DiagnosticsQueue&) = delete;
    
        DiagnosticsQueue& operator=(
            const DiagnosticsQueue&) = delete;
    
        DiagnosticsQueue(
            DiagnosticsQueue&&) = delete;
    
        DiagnosticsQueue& operator=(
            DiagnosticsQueue&&) = delete;

        ~DiagnosticsQueue() override = default;

        struct Message
        {
            enum class EType : uint8_t
            {
                HeartBeat,
                StackData,
                LogEntry,
                MemoryData,
                QueueData,
                ApplicationData,
                Info
            };

            EType type = EType::HeartBeat;

            struct Header
            {
                Types::ETaskId taskId = Types::ETaskId::ApplicationsTask;
                std::chrono::microseconds timeStamp = {};
            };

            union 
            {
                struct
                {
                    Header header = {};
                } heartBeat;

                struct
                {
                    Header header = {};
                    uint32_t freeBytes = 0;
                } stackData;

                struct 
                {
                    Header header = {};
                    Types::ELogLevel logLevel = Types::ELogLevel::Debug;
                    std::array<char, DiagnosticsQueue::MAX_LOG_ENTRY_TEXT_LENGTH> text = {};
                } logEntry;

                struct
                {
                    Header header = {};
                    uint32_t heapFree = 0;
                    uint32_t heapMinFree = 0;
                    uint32_t largestFreeBlock = 0;
                } memoryData;

                struct
                {
                    Header header = {};
                    uint16_t filled = 0;
                    uint16_t capacity = 0;
                    uint32_t dropped = 0;
                    std::array<char, DiagnosticsQueue::MAX_QUEUE_NAME_LENGTH> queueName = {};
                } queueData;

                struct
                {
                    Header header = {};
                    std::array<char, DiagnosticsQueue::MAX_APP_NAME_LENGTH> appName = {};
                    uint32_t timeInStateMs = 0;
                    Types::EApplicationState state = Types::EApplicationState::Idle;
                } applicationData;

                struct
                {
                    Header header = {};
                    std::array<char, DiagnosticsQueue::MAX_INFO_KEY_LENGTH> key = {};
                    std::array<char, DiagnosticsQueue::MAX_INFO_VALUE_LENGTH> value = {};
                } info;
            };
        };

        /// @brief Covers the heartbeats between two DiagnosticsTask drains.
        /// @details The DiagnosticsTask drains the queue in each loop. 64 entries
        /// of 280 bytes save about 262 KB SRAM compared to 1000 entries.
        constexpr static uint32_t MESSAGE_QUEUE_LENGTH = 64;
        constexpr static uint32_t SYSTEM_INFO_FACT_COUNT = 10;
        constexpr static uint32_t MESSAGE_QUEUE_ITEM_SIZE = sizeof(Message);    
    };

    static_assert(sizeof(DiagnosticsQueue::Message) == 280u,
        "DiagnosticsQueue Message must stay 280 bytes");
}
