// @file SevenSegmentsDisplaysQueueReader.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SevenSegmentsDisplaysQueueReader.hpp"
#include "../SevenSegmentsDisplays/Tm1637DomainModel.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"

namespace M40::SevenSegmentsDisplays
{
    SevenSegmentsDisplaysQueueReader::SevenSegmentsDisplaysQueueReader(
        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue& sevenSegmentsDisplaysQueue,
        M40::SevenSegmentsDisplays::Tm1637DomainModelArray& tm1637Array,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :  
        M30::QueueProcessor(assert, log, stringUtilities),
        _tm1637Array(tm1637Array)
    {
        SetQueue(sevenSegmentsDisplaysQueue);
    }

    M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue& 
        SevenSegmentsDisplaysQueueReader::GetSevenSegmentsDisplaysQueue()
    {
        return static_cast<M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue&>(GetQueue());
    }

    bool SevenSegmentsDisplaysQueueReader::HandleMessage()
    {
        bool handled = false;

        M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message message = {};
        auto& queue = GetSevenSegmentsDisplaysQueue();
        if (auto& rtosQueue = queue.GetRtosQueue(); rtosQueue.Receive(&message, 0))
        {
            switch (message.type)
            {
                case M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message::EType::Tm1637Enable:
                {
                    Tm1637DomainModel& tm1637 = GetTm1637ById(message.tm1637Enable.id);
                    tm1637.Enable(message.tm1637Enable.on);
                }
                break;

                case M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message::EType::Tm1637Brightness:
                {
                    Tm1637DomainModel& tm1637 = GetTm1637ById(message.tm1637Brightness.id);
                    tm1637.SetBrightness(message.tm1637Brightness.brightness);
                }
                break;

                case M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message::EType::Tm1637Value:
                {
                    Tm1637DomainModel& tm1637 = GetTm1637ById(message.tm1637Value.id);
                    tm1637.SetValue(message.tm1637Value.value);
                }
                break;

                case M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message::EType::Tm1637Time:
                {
                    Tm1637DomainModel& tm1637 = GetTm1637ById(message.tm1637Time.id);
                    GetAssert().Equals(
                        M30::Types::ETaskId::SevenSegmentsDisplaysTask,
                        tm1637.GetTm1637DeviceModel().GetNumberOfDigits(),
                        4, 
                        "digits");
                    tm1637.SetTime(message.tm1637Time.first, message.tm1637Time.second);
                }
                break;

                default:
                    GetAssert().Fail(
                        M30::Types::ETaskId::SevenSegmentsDisplaysTask, "Unknown message type");
                    break;
            }
            handled = true;
        }
        return handled;
    }

    Tm1637DomainModel& SevenSegmentsDisplaysQueueReader::GetTm1637ById(
        M30::Types::ETm1637Id tm1637Id)
    {
        return *_tm1637Array[static_cast<uint8_t>(tm1637Id)];
    }
}
