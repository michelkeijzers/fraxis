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
                Lcd2004Line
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
            };
        };

        constexpr static uint32_t MESSAGE_QUEUE_LENGTH = 100;

        constexpr static uint32_t MESSAGE_QUEUE_ITEM_SIZE = sizeof(Message);
    };
}
