// @file I2sOutputQueueReader.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2sOutputQueueReader.hpp"
#include "../../M30_Messages/I2s/I2sOutputQueue.hpp"
#include "../../M81_RtosServices/RtosQueue/RtosQueue.hpp"

namespace M40::I2s
{
    I2sOutputQueueReader::I2sOutputQueueReader(
        I2sOutputQueue& i2sOutputQueue,
        I2sDac& i2sDac,
        I2sMicrophone& i2sMicrophone,
        I2sMixer& i2sMixer,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :
        M30::QueueProcessor(assert, log, stringUtilities),
        _i2sDac(i2sDac),
        _i2sMicrophone(i2sMicrophone),
        _i2sMixer(i2sMixer)
    {
        SetQueue(i2sOutputQueue);
    }

    bool I2sOutputQueueReader::HandleMessage()
    {
        I2sOutputQueue::Message message;
        if (!GetI2sOutputQueue().GetRtosQueue().Receive(&message, 0))
        {
            return false;
        }

        switch (message.type)
        {
            case I2sOutputQueue::Message::EType::PlaySamples:
            {
                _i2sDac.WriteSamples(message.playSamples.buffer, message.playSamples.length);
                break;
            }

            case I2sOutputQueue::Message::EType::PlayWavFile:
            {
                break;
            }

            default:
                break;
        }

        return true;
    }

    I2sOutputQueue& I2sOutputQueueReader::GetI2sOutputQueue()
    {
        return static_cast<I2sOutputQueue&>(GetQueue());
    }
}
