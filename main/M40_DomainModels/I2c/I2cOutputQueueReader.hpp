// @file I2cOutputQueueReader.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/Types.hpp"
#include "../../M30_Messages/QueueProcessor.hpp"

namespace M30::I2c { class I2cOutputQueue; }

namespace M40::I2c
{
    class Lcd2004DomainModel;
    class Tm1637DomainModel;
    class IoPinsDomainModel;

    class I2cOutputQueueReader : public M30::QueueProcessor
    {
    public:
        I2cOutputQueueReader(
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities,
            M30::I2c::I2cOutputQueue& i2cOutputQueue,  
            Lcd2004DomainModel& lcd2004, 
            IoPinsDomainModel& ioPins);

        I2cOutputQueueReader(
            const I2cOutputQueueReader&) = default;
    
        I2cOutputQueueReader& operator=(
            const I2cOutputQueueReader&) = default;
    
        I2cOutputQueueReader(
            I2cOutputQueueReader&&) = default;
    
        I2cOutputQueueReader& operator=(
            I2cOutputQueueReader&&) = default;

        ~I2cOutputQueueReader() override = default;
    
        bool HandleMessage();

    private:
        M30::I2c::I2cOutputQueue& GetI2cOutputQueue();
    
        Tm1637DomainModel& GetTm1637ById(
            M30::Types::ETm1637Id tm1637Id);

        Lcd2004DomainModel& _lcd2004;

        IoPinsDomainModel& _ioPins;
    };
}
