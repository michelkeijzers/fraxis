// @file Lcd2004DomainModelConstants.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M40::I2c
{
    class Lcd2004DomainModelConstants
    {
    public:
        static constexpr uint8_t NUMBER_OF_LINES = 4;

        static constexpr uint8_t LINE_WIDTH = 20;

        static constexpr uint8_t NUMBER_OF_CUSTOM_CHARACTERS = 8;

        static constexpr uint8_t CUSTOM_CHARACTER_DATA_LENGTH = 8; // bytes for data
    };
}
