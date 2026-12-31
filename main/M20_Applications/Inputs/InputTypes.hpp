// @file InputTypes.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/Types.hpp"
#include <cstddef>
#include <cstdint>

namespace M20::Inputs
{
    inline constexpr std::size_t NUMBER_OF_INPUTS =
        static_cast<std::size_t>(M30::Types::EInputId::Last);

    enum class EInputKind : uint8_t
    {
        Disabled,
        SinglePress,
        DoublePress,
        LongPress,
        RepeatLongPress
    };

    enum class EInputEvent : uint8_t
    {
        Pressed,
        Released,
        SinglePress,
        DoublePress,
        LongPressStart,
        Repeat
    };

    struct InputSettings
    {
        EInputKind kind{ EInputKind::SinglePress };
        uint16_t debounceMs{ 5 };
        uint16_t doublePressGapMs{ 0 };
        uint16_t longPressStartMs{ 0 };
        uint16_t repeatIntervalMs{ 0 };

        [[nodiscard]] constexpr bool IsValid() const
        {
            switch (kind)
            {
            case EInputKind::Disabled:
            case EInputKind::SinglePress:
                return true;

            case EInputKind::DoublePress:
                return doublePressGapMs > 0;

            case EInputKind::LongPress:
                return longPressStartMs > 0;

            case EInputKind::RepeatLongPress:
                return (longPressStartMs > 0) && (repeatIntervalMs > 0);
            }

            return false;
        }
    };
}
