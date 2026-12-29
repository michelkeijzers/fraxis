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
            using PanelId = M30::Types::ELedPanelId;
        
            switch (ledStripsMessage.type)
            {
                case Brightness:
                    _ledStrips.SetBrightness(ledStripsMessage.brightness.percentage);
                    break;

                case Pixel:
                {
                    const PanelId panelId =
                        ledStripsMessage.pixel.panelId;
                    if (static_cast<uint8_t>(panelId) >=
                        LedStripsDomainModel::NUMBER_OF_LED_PANELS)
                    {
                        GetAssert().Fail(
                            M30::Types::ETaskId::LedStripsTask,
                            "Unknown LED panel");
                        break;
                    }
                    if (panelId == PanelId::Strips5x72)
                    {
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
                    }
                    else
                    {
                        GetAssert().IsBetween(
                            M30::Types::ETaskId::LedStripsTask, 
                            ledStripsMessage.pixel.xPosition,
                            0, 
                            LedStripsDomainModel::LED_MATRIX_SIZE, 
                            "Matrix x");
                        GetAssert().IsBetween(
                            M30::Types::ETaskId::LedStripsTask, 
                            ledStripsMessage.pixel.yPosition,
                            0, 
                            LedStripsDomainModel::LED_MATRIX_SIZE, 
                            "Matrix y");
                    }
                    position.Set(
                        ledStripsMessage.pixel.xPosition, ledStripsMessage.pixel.yPosition);

                    color.Set(
                        ledStripsMessage.pixel.red, 
                        ledStripsMessage.pixel.green, 
                        ledStripsMessage.pixel.blue);
                    _ledStrips.SetPixel(panelId, position, color);
                    break;
                }

                case FrameReady:
                {
                    const PanelId panelId =
                        ledStripsMessage.frameReady.panelId;
                    if (static_cast<uint8_t>(panelId) >=
                        LedStripsDomainModel::NUMBER_OF_LED_PANELS)
                    {
                        GetAssert().Fail(
                            M30::Types::ETaskId::LedStripsTask,
                            "Unknown LED panel");
                        break;
                    }
                    _ledStrips.SetFrameReady(panelId);
                    break;
                }

                default:
                    GetAssert().Fail(M30::Types::ETaskId::LedStripsTask, "Unknown message type");
                    break;
            }
            handled = true;
        }
        return handled;
    }
}
