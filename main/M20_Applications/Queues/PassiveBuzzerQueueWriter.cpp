// @file PassiveBuzzerQueueWriter.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerQueueWriter.hpp"
#include "../../M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M40_DomainModels/PassiveBuzzer/PassiveBuzzerDomainModel.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M90_Utilities/String/StringUtilities.hpp"
#include "../ApplicationsManager.hpp"

namespace M20::Queues
{
    PassiveBuzzerQueueWriter::PassiveBuzzerQueueWriter(
        M90::Assert::IAssert& assert, M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M30::PassiveBuzzer::PassiveBuzzerQueue& passiveBuzzerQueue,
        ApplicationsManager& applicationsManager)
        : M30::QueueProcessor(assert, log, stringUtilities),
          _applicationsManager(applicationsManager)
    {
        SetQueue(passiveBuzzerQueue);
    }

    M30::PassiveBuzzer::PassiveBuzzerQueue& 
    PassiveBuzzerQueueWriter::GetPassiveBuzzerQueue()
    {
        return static_cast<M30::PassiveBuzzer::PassiveBuzzerQueue& >(
            GetQueue());
    }
} // namespace M20::Queues
