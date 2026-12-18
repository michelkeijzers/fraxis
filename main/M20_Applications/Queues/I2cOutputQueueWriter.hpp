// @file I2cOutputQueueWriter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../../M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.hpp"
#include <array>
#include <cstdint>
#include <string>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M30::I2c
{
    class I2cOutputQueue;
}

namespace M20
{
    class ApplicationsManager;
}

namespace M20::Queues
{
    class I2cOutputQueueWriter : public M30::QueueProcessor
    {
    public:
        I2cOutputQueueWriter(M90::Assert::IAssert& assert, M90::Log::ILog& log,
                             M90::String::IStringUtilities& stringUtilities,
                             M30::I2c::I2cOutputQueue& i2cOutputQueue,
                             M20::ApplicationsManager& applicationsManager);

        I2cOutputQueueWriter(const I2cOutputQueueWriter& ) = delete;

        I2cOutputQueueWriter& operator=(const I2cOutputQueueWriter& ) = delete;

        I2cOutputQueueWriter(I2cOutputQueueWriter &&) = delete;

        I2cOutputQueueWriter& operator=(I2cOutputQueueWriter &&) = delete;

        ~I2cOutputQueueWriter() override = default;

        void SendLed(M30::Types::ELedId, bool state);

        void SendLcd2004PredefinedCharacter(uint8_t slotIndex,
                                            uint8_t predefinedCharacterIndex);

        void SendLcd2004CustomCharacter(
            uint8_t slotIndex,
            std::array<
                uint8_t,
                M40::I2c::Lcd2004DomainModel::CUSTOM_CHARACTER_DATA_LENGTH>
                data);

        void SendLcd2004Line(uint8_t lineNumber, std::string_view line);

    private:
        M30::I2c::I2cOutputQueue& GetI2cOutputQueue();

        M20::ApplicationsManager& _applicationsManager;
    };
} // namespace M20::Queues
