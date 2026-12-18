// @file LedStripsQueueReader.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "LedStripsQueueReader.hpp"
#include "LedStripsDomainModel.hpp"
#include "../../M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"

namespace M40::LedStrips
{
    LedStripsQueueReader::LedStripsQueueReader(
        M30::LedStrips::LedStripsQueue& ledStripsQueue, 
        LedStripsDomainModel& ledStrips,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    : 
        M30::QueueProcessor(assert, log, stringUtilities),
        _ledStrips(ledStrips)
    {
        SetQueue(ledStripsQueue);
    }

    M30::LedStrips::LedStripsQueue& LedStripsQueueReader::GetLedStripsQueue() 
    {
        return static_cast<M30::LedStrips::LedStripsQueue&>(GetQueue());
    }

    bool LedStripsQueueReader::HandleMessage() 
    {
        bool handled = false;

        if (M30::LedStrips::LedStripsQueue::Message ledStripsMessage; 
            GetLedStripsQueue().GetRtosQueue().Receive(&ledStripsMessage, 0))
        {
            M30::LedStrips::Position position;
            M30::LedStrips::Color color;

            using enum M30::LedStrips::LedStripsQueue::Message::EType;
        
            switch (ledStripsMessage.type)
            {
                case Brightness:
                    _ledStrips.SetBrightness(ledStripsMessage.brightness.percentage);
                    break;

                case Pixel:
                    if (_ledStrips.GetOrientation() == 
                        M30::Types::ELedStripsOrientation::Horizontal)
                    {
                        GetAssert().IsBetween(
                            M30::Types::ETaskId::LedStripsTask, 
                            ledStripsMessage.pixel.xPosition,
                            0, 
                            LedStripsDomainModel::NUMBER_OF_LEDS_PER_LED_STRIP, 
                            "Hor x");
                        GetAssert().IsBetween(
                            M30::Types::ETaskId::LedStripsTask, 
                            ledStripsMessage.pixel.yPosition,
                            0, 
                            LedStripsDomainModel::NUMBER_OF_LED_STRIPS, 
                            "Hor y");
                    }
                    else
                    {
                        GetAssert().IsBetween(
                            M30::Types::ETaskId::LedStripsTask, 
                            ledStripsMessage.pixel.xPosition,
                            0, 
                            LedStripsDomainModel::NUMBER_OF_LED_STRIPS, 
                            "Ver x");
                        GetAssert().IsBetween(
                            M30::Types::ETaskId::LedStripsTask, 
                            ledStripsMessage.pixel.yPosition,
                            0, 
                            LedStripsDomainModel::NUMBER_OF_LEDS_PER_LED_STRIP, 
                            "Ver y");

                    }
                    position.Set(
                        ledStripsMessage.pixel.xPosition, ledStripsMessage.pixel.yPosition);

                    color.Set(
                        ledStripsMessage.pixel.red, 
                        ledStripsMessage.pixel.green, 
                        ledStripsMessage.pixel.blue);
                    _ledStrips.SetPixel(position, color);
                    break;

                case FrameReady:
                    _ledStrips.SetFrameReady();
                    break;

                default:
                    GetAssert().Fail(M30::Types::ETaskId::LedStripsTask, "Unknown message type");
                    break;
            }
            handled = true;
        }
        return handled;
    }
}
