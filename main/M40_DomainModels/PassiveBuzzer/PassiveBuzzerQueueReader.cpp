// @file PassiveBuzzerQueueReader.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerQueueReader.hpp"
#include "../../M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"

namespace M40::PassiveBuzzer
{
    PassiveBuzzerQueueReader::PassiveBuzzerQueueReader(
        M30::PassiveBuzzer::PassiveBuzzerQueue& passiveBuzzerQueue,
        PassiveBuzzerDomainModel& passiveBuzzer,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :
        M30::QueueProcessor(assert, log, stringUtilities),
        _passiveBuzzer(passiveBuzzer)
    {
        SetQueue(passiveBuzzerQueue);
    }

    bool PassiveBuzzerQueueReader::HandleMessage()
    {
        M30::PassiveBuzzer::PassiveBuzzerQueue::Message message;
        if (!GetPassiveBuzzerQueue().GetRtosQueue().Receive(&message, 0))
        {
            return false;
        }

        switch (message.type)
        {
            case M30::PassiveBuzzer::PassiveBuzzerQueue::Message::EType::Play:
            {
                _passiveBuzzer.Start();
                break;
            }
            case M30::PassiveBuzzer::PassiveBuzzerQueue::Message::EType::Stop:
            {
                _passiveBuzzer.Stop();
                break;
            }
            case M30::PassiveBuzzer::PassiveBuzzerQueue::Message::EType::SetFrequency:
            {
                _passiveBuzzer.SetFrequency(message.setFrequency.frequency);
                break;
            }
            case M30::PassiveBuzzer::PassiveBuzzerQueue::Message::EType::SetDutyCycle:
            {
                _passiveBuzzer.SetDutyCyclePercentage(
                    message.setDutyCycle.dutyCyclePercentage);
                break;
            }
            default:
                break;
        }

        return true;
    }

    M30::PassiveBuzzer::PassiveBuzzerQueue& PassiveBuzzerQueueReader::GetPassiveBuzzerQueue()
    {
        return static_cast<M30::PassiveBuzzer::PassiveBuzzerQueue&>(GetQueue());
    }
}
