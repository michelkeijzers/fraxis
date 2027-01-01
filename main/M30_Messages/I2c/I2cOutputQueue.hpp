// @file I2cOutputQueue.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../Types.hpp"
#include "../Queue.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelConstants.hpp"
#include <array>
#include <memory> 

namespace M81::RtosQueue
{
    class IRtosQueue;
}

namespace M30::I2c
{
    class I2cOutputQueue : public Queue
    {
    public:
        I2cOutputQueue(
            M81::RtosQueue::IRtosQueue& rtosQueue);

        I2cOutputQueue(
            const I2cOutputQueue&) = delete;
    
        I2cOutputQueue& operator=(
            const I2cOutputQueue&) = delete;
    
        I2cOutputQueue(
            I2cOutputQueue&&) = delete;
    
        I2cOutputQueue& operator=(
            I2cOutputQueue&&) = delete;

        ~I2cOutputQueue() override = default;

        struct Message
        {
            enum class EType : uint8_t
            {
                Led,
                Lcd2004PredefinedCharacter,
                Lcd2004CustomCharacter,
                Lcd2004Line,
                Lcd2004ClearScreen,
                Lcd2004ReturnHome,
                Lcd2004DisplayEnabled,
                Lcd2004BacklightEnabled,
                Lcd2004CursorPosition,
                Lcd2004CursorEnabled
            };

            EType type = EType::Led;

            union 
            {
                struct
                {
                    Types::ELedId id = Types::ELedId::Player1;
                    bool state = false;
                } led;
                            struct
                {
                    uint8_t slotIndex = 0;
                    uint8_t predefinedCharacterIndex = 0;
                } lcd2004PredefinedCharacter;

                struct
                {
                    uint8_t slotIndex = 0;
                    std::array<
                        uint8_t, 
                        M40::I2c::Lcd2004DomainModelConstants::CUSTOM_CHARACTER_DATA_LENGTH> 
                            data = {};
                } lcd2004CustomCharacter;

                struct
                {
                    uint8_t number = 0;
                    // Add one byte for ending \0
                    std::array<
                        char, M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH + 1> content = {};
                } lcd2004Line;

                struct
                {
                } lcd2004ClearScreen;

                struct
                {
                } lcd2004ReturnHome;

                struct
                {
                    bool enabled = false;
                } lcd2004DisplayEnabled;

                struct
                {
                    bool enabled = false;
                } lcd2004BacklightEnabled;

                struct
                {
                    uint8_t row = 0;
                    uint8_t column = 0;
                } lcd2004CursorPosition;

                struct
                {
                    bool enabled = false;
                } lcd2004CursorEnabled;
            };
        };

        constexpr static uint32_t MESSAGE_QUEUE_LENGTH = 100;

        constexpr static uint32_t MESSAGE_QUEUE_ITEM_SIZE = sizeof(Message);
    };
}
