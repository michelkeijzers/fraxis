// @file DiagnosticsTestHelpers.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace diagnostics_test
{
    inline uint8_t ComputeCrc(std::string_view body)
    {
        uint8_t crc = 0u;
        for (const char character : body)
        {
            crc ^= static_cast<uint8_t>(character);
            for (uint8_t bit = 0u; bit < 8u; ++bit)
            {
                const bool topBitSet = (crc & 0x80u) != 0u;
                crc = static_cast<uint8_t>(crc << 1u);
                if (topBitSet)
                {
                    crc = static_cast<uint8_t>(crc ^ 0x07u);
                }
            }
        }
        return crc;
    }

    inline std::string MakeLine(std::string_view body)
    {
        static constexpr char HEX_DIGITS[] = "0123456789ABCDEF";
        const uint8_t crc = ComputeCrc(body);
        std::string line(body);
        line += '*';
        line += HEX_DIGITS[(crc >> 4u) & 0x0Fu];
        line += HEX_DIGITS[crc & 0x0Fu];
        return line;
    }
}
