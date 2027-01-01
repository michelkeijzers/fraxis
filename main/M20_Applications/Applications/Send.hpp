// @file Send.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelConstants.hpp"
#include <cstdint>
#include <string>

namespace M90::Assert
{
    class IAssert;
}

namespace M20::Queues
{
    class QueueWriters;
}

namespace M20::Applications
{
    class Send
    {
    public:
        explicit Send(M90::Assert::IAssert& assert);

        Send(const Send& ) = delete;

        Send& operator=(const Send& ) = delete;

        Send(Send &&) = delete;

        Send& operator=(Send &&) = delete;

        ~Send() = default;

        /// @defgroup I2C @{
        ///   @defgroup MCP23017 @{

        void SetQueueWriters(M20::Queues::QueueWriters& queueWriters);

        void Led(M30::Types::ELedId ledId, bool state);

        ///   @} MCP23017

        ///   @defgroup LCD2004 @{

        void PredefinedCharacter(uint8_t slotIndex,
                                 uint8_t predefinedCharacterIndex);

        void CustomCharacter(
            uint8_t slotIndex,
            std::array<
                uint8_t,
                M40::I2c::Lcd2004DomainModelConstants::CUSTOM_CHARACTER_DATA_LENGTH>
                data);

        void Line(uint8_t lineNumber, std::string_view line);

        void ClearScreen();

        void ReturnHome();

        void DisplayEnabled(bool enabled);

        void BacklightEnabled(bool enabled);

        void CursorPosition(uint8_t row, uint8_t column);

        void CursorEnabled(bool enabled);

        ///   @} LCD2004
        /// @} I2C

        /// @defgroup TM1637 @{

        void Tm1637Enable(M30::Types::ETm1637Id tm1637Id, bool enable);

        void Tm1637Brightness(M30::Types::ETm1637Id tm1637Id,
                              uint8_t brightness);

        void Value(M30::Types::ETm1637Id tm1637Id, uint32_t value);

        void Time(M30::Types::ETm1637Id tm1637Id, uint8_t first,
                  uint8_t second);

        /// @} TM1637

        /// @defgroup LedStrips @{

        /// @brief Sets the brightness for all LED panels.
        void LedStripsBrightness(uint8_t brightness);

        void Pixel(M30::Types::ELedPanelId panelId,
                   uint8_t x_position, uint8_t y_position, uint8_t red,
                   uint8_t green, uint8_t blue);

        void FrameReady(M30::Types::ELedPanelId panelId);

        /// @} LedStrips

        /// @defgroup PassiveBuzzer @{

        void BuzzerPlay(M30::Types::EPassiveBuzzerId passiveBuzzerId);

        void BuzzerStop(M30::Types::EPassiveBuzzerId passiveBuzzerId);

        void BuzzerFrequency(
            M30::Types::EPassiveBuzzerId passiveBuzzerId,
            uint32_t frequency);

        void BuzzerDutyCycle(
            M30::Types::EPassiveBuzzerId passiveBuzzerId,
            uint8_t dutyCyclePercentage);

        /// @} PassiveBuzzer

        /// @defgroup MicroSdCard @{

        // NOSONAR TODO SPI

        // @} MicroSdCard

    private:
        M90::Assert::IAssert& _assert;

        M20::Queues::QueueWriters *_queueWriters;
    };
} // namespace M20::Applications
