// @file Send.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Send.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelConstants.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../Queues/I2cOutputQueueWriter.hpp"
#include "../Queues/LedStripsQueueWriter.hpp"
#include "../Queues/PassiveBuzzerQueueWriter.hpp"
#include "../Queues/QueueWriters.hpp"
#include "../Queues/SevenSegmentsDisplaysQueueWriter.hpp"

namespace M20::Applications
{
    using M20::Queues::QueueWriters;

    Send::Send(M90::Assert::IAssert& assert)
        : _assert(assert), _queueWriters(nullptr)
    {
        // No functionality required.
    }

    void Send::SetQueueWriters(QueueWriters& queueWriters)
    {
        _queueWriters = &queueWriters;
    }

    void Send::Led(M30::Types::ELedId ledId, bool state)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetI2cOutputQueueWriter().SendLed(ledId, state);
    }

    void Send::PredefinedCharacter(uint8_t slotIndex,
                                   uint8_t predefinedCharacterIndex)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetI2cOutputQueueWriter().SendLcd2004PredefinedCharacter(
            slotIndex, predefinedCharacterIndex);
    }

    void Send::CustomCharacter(
        uint8_t slotIndex,
        std::array<uint8_t,
                   M40::I2c::Lcd2004DomainModelConstants::CUSTOM_CHARACTER_DATA_LENGTH>
            data)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetI2cOutputQueueWriter().SendLcd2004CustomCharacter(
            slotIndex, data);
    }

    void Send::Line(uint8_t lineNumber, std::string_view line)
    {
        _assert.Equals(M30::Types::ETaskId::ApplicationsTask,
                       static_cast<uint8_t>(line.length()),
                       M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH,
                       "Line lengths must be exactly 20 characters");

        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetI2cOutputQueueWriter().SendLcd2004Line(lineNumber,
                                                                 line);
    }

    void Send::ClearScreen()
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetI2cOutputQueueWriter().SendLcd2004ClearScreen();
    }

    void Send::ReturnHome()
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetI2cOutputQueueWriter().SendLcd2004ReturnHome();
    }

    void Send::DisplayEnabled(bool enabled)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetI2cOutputQueueWriter().SendLcd2004DisplayEnabled(
            enabled);
    }

    void Send::BacklightEnabled(bool enabled)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetI2cOutputQueueWriter().SendLcd2004BacklightEnabled(
            enabled);
    }

    void Send::CursorPosition(uint8_t row, uint8_t column)
    {
        _assert.IsBetween(M30::Types::ETaskId::ApplicationsTask,
                          row,
                          0,
                          M40::I2c::Lcd2004DomainModelConstants::NUMBER_OF_LINES,
                          "Cursor row must be between 0 and 3");
        _assert.IsBetween(M30::Types::ETaskId::ApplicationsTask,
                          column,
                          0,
                          M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH,
                          "Cursor column must be between 0 and 19");
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetI2cOutputQueueWriter().SendLcd2004CursorPosition(
            row, column);
    }

    void Send::CursorEnabled(bool enabled)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetI2cOutputQueueWriter().SendLcd2004CursorEnabled(
            enabled);
    }

    void Send::Tm1637Enable(M30::Types::ETm1637Id tm1637Id, bool on)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetSevenSegmentsDisplaysQueueWriter().SendTm1637Enable(
            tm1637Id, on);
    }

    void Send::Tm1637Brightness(M30::Types::ETm1637Id tm1637Id,
                                uint8_t brightness)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetSevenSegmentsDisplaysQueueWriter()
            .SendTm1637Brightness(tm1637Id, brightness);
    }

    void Send::Value(M30::Types::ETm1637Id tm1637Id, uint32_t value)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetSevenSegmentsDisplaysQueueWriter().SendTm1637Value(
            tm1637Id, value);
    }

    void Send::Time(M30::Types::ETm1637Id tm1637Id, uint8_t first,
                    uint8_t second)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetSevenSegmentsDisplaysQueueWriter().SendTm1637Time(
            tm1637Id, first, second);
    }

    void Send::LedStripsBrightness(uint8_t brightness)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetLedStripsQueueWriter().SendLedStripsBrightness(
            brightness);
    }

    void Send::Pixel(M30::Types::ELedPanelId panelId,
                     uint8_t x, uint8_t y, uint8_t red, uint8_t green,
                     uint8_t blue)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetLedStripsQueueWriter().SendPixel(
            panelId, x, y, red, green, blue);
    }

    void Send::FrameReady(M30::Types::ELedPanelId panelId)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetLedStripsQueueWriter().SendFrameReady(panelId);
    }

    void Send::BuzzerPlay(M30::Types::EPassiveBuzzerId passiveBuzzerId)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetPassiveBuzzerQueueWriter().SendPlay(
            passiveBuzzerId);
    }

    void Send::BuzzerStop(M30::Types::EPassiveBuzzerId passiveBuzzerId)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetPassiveBuzzerQueueWriter().SendStop(
            passiveBuzzerId);
    }

    void Send::BuzzerFrequency(
        M30::Types::EPassiveBuzzerId passiveBuzzerId,
        uint32_t frequency)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetPassiveBuzzerQueueWriter().SendFrequency(
            passiveBuzzerId, frequency);
    }

    void Send::BuzzerDutyCycle(
        M30::Types::EPassiveBuzzerId passiveBuzzerId,
        uint8_t dutyCyclePercentage)
    {
        _assert.IsNotNullptr(M30::Types::ETaskId::ApplicationsTask,
                             _queueWriters, "_queueWriters");
        _queueWriters->GetPassiveBuzzerQueueWriter().SendDutyCycle(
            passiveBuzzerId, dutyCyclePercentage);
    }
} // namespace M20::Applications
