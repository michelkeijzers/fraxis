// @file JoystickDirectionResolver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "InputTypes.hpp"
#include <array>
#include <cstddef>
#include <optional>

namespace M20::Inputs
{
    /// @brief Rebuilds joystick directions from debounced direction inputs.
    class JoystickDirectionResolver
    {
    public:
        struct DirectionChange
        {
            M30::Types::EJoystickId joystickId;
            M30::Types::EJoystickDirection direction;
        };

        static constexpr std::size_t NUMBER_OF_JOYSTICKS = 2;
        static constexpr std::size_t NUMBER_OF_DIRECTIONS = 4;

        JoystickDirectionResolver();

        JoystickDirectionResolver(const JoystickDirectionResolver&) = default;

        JoystickDirectionResolver& operator=(
            const JoystickDirectionResolver&) = default;

        JoystickDirectionResolver(JoystickDirectionResolver&&) = default;

        JoystickDirectionResolver& operator=(
            JoystickDirectionResolver&&) = default;

        ~JoystickDirectionResolver() = default;

        [[nodiscard]] bool IsDirectionInput(
            M30::Types::EInputId inputId) const;

        [[nodiscard]] std::optional<DirectionChange> OnInputEvent(
            M30::Types::EInputId inputId,
            EInputEvent event);

        void ClearInput(M30::Types::EInputId inputId);

        void Reset();

        [[nodiscard]] M30::Types::EJoystickDirection GetDirection(
            M30::Types::EJoystickId joystickId) const;

    private:
        enum class EBit : std::size_t
        {
            Up = 0,
            Right = 1,
            Down = 2,
            Left = 3
        };

        static bool TryMap(
            M30::Types::EInputId inputId,
            std::size_t& joystickIndex,
            std::size_t& bitIndex);

        bool UpdateDirection(std::size_t joystickIndex);

        std::array<
            std::array<bool, NUMBER_OF_DIRECTIONS>,
            NUMBER_OF_JOYSTICKS> _pressed{};

        std::array<
            M30::Types::EJoystickDirection,
            NUMBER_OF_JOYSTICKS> _directions{};
    };
}
