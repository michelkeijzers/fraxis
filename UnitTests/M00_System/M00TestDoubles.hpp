// @file M00TestDoubles.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only
//
// Shared test doubles for the M00 system host unit tests.

#pragma once

#include "Mocks.hpp"
#include "M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include <deque>

namespace ut
{
    class CapturingDiagnosticsRtosQueue final : public M81::RtosQueue::IRtosQueue
    {
    public:
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        bool Send(const void* itemToQueue, uint32_t /*msToWait*/) override
        {
            if (itemToQueue == nullptr || !sendResult)
            {
                return false;
            }

            sent.push_back(*static_cast<const Message*>(itemToQueue));
            return true;
        }

        bool Receive(void* item, uint32_t /*msToWait*/) override
        {
            if (incoming.empty())
            {
                return false;
            }

            *static_cast<Message*>(item) = incoming.front();
            incoming.pop_front();
            return true;
        }

        bool Peek(void* item, uint32_t /*ticksToWait*/) override
        {
            if (incoming.empty())
            {
                return false;
            }

            if (item != nullptr)
            {
                *static_cast<Message*>(item) = incoming.front();
            }
            return true;
        }

        [[nodiscard]] uint32_t MessagesWaiting() const override
        {
            return static_cast<uint32_t>(incoming.size());
        }

        [[nodiscard]] uint32_t SpacesAvailable() const override
        {
            return 0;
        }

        std::deque<Message> sent;
        std::deque<Message> incoming;
        bool sendResult = true;
    };
}
