// @file DiagnosticsQueueReader.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"

namespace M30::Diagnostics { class DiagnosticsQueue; }
namespace M00
{
class DiagnosticsManager;
class WatchDog;
}

namespace M00::Queues
{
    class DiagnosticsQueueReader : public M30::QueueProcessor
    {
    public:
        DiagnosticsQueueReader(
            M30::Diagnostics::DiagnosticsQueue& diagnosticsQueue, 
            WatchDog& watchDog, 
            DiagnosticsManager& diagnosticsManager,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        DiagnosticsQueueReader(
            const DiagnosticsQueueReader&) = delete;
    
        DiagnosticsQueueReader& operator=(
            const DiagnosticsQueueReader&) = delete;
    
        DiagnosticsQueueReader(
            DiagnosticsQueueReader&&) = delete;
    
        DiagnosticsQueueReader& operator=(
            DiagnosticsQueueReader&&) = delete;

        ~DiagnosticsQueueReader() override = default;
    
        bool HandleMessage();

    private:
        M30::Diagnostics::DiagnosticsQueue& GetDiagnosticsQueue();
    
        WatchDog& _watchDog;

        M00::DiagnosticsManager& _diagnosticsManager;
    };
}
