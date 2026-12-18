#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"
#include <cstdint>

namespace M30::LedStrips { class LedStripsQueue; }
class ApplicationsManager;

class LedStripsQueueWriter : public M30::QueueProcessor
{
public:
    LedStripsQueueWriter(
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities,
        M30::LedStrips::LedStripsQueue& i2cInputQueue, 
        ApplicationsManager& applicationsManager);

    LedStripsQueueWriter(
        const LedStripsQueueWriter&) = delete;
    
    LedStripsQueueWriter& operator=(
        const LedStripsQueueWriter&) = delete;
    
    LedStripsQueueWriter(
        LedStripsQueueWriter&&) = delete;
    
    LedStripsQueueWriter& operator=(
        LedStripsQueueWriter&&) = delete;

    ~LedStripsQueueWriter() override = default;
    
    void SendLedStripsBrightness(
        uint8_t brightness);
        
    void SendPixel(
        uint8_t xPosition, 
        uint8_t yPosition, 
        uint8_t red, 
        uint8_t green, 
        uint8_t blue);

    void SendFrameReady();

private:
    M30::LedStrips::LedStripsQueue& GetLedStripsQueue();

    ApplicationsManager& _applicationsManager;
};
