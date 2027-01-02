// @file PlayerIdStates.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M20_Applications/ApplicationCommandsResolver.hpp"
#include "../../M20_Applications/Applications/ApplicationIds.hpp"
#include <array>
#include <cstdint>
#include <string_view>

namespace M27::States
{
    class States;

    /// @brief State S903: the player enters the initials for a new highscore.
    class PlayerIdStates
    {
    public:
        static constexpr uint8_t NAME_LENGTH = 3;

        PlayerIdStates(
            States& states,
            M20::ApplicationCommandsResolver applicationCommandsResolver);

        PlayerIdStates(
            const PlayerIdStates&) = delete;

        PlayerIdStates& operator=(
            const PlayerIdStates&) = delete;

        PlayerIdStates(
            PlayerIdStates&&) = delete;

        PlayerIdStates& operator=(
            PlayerIdStates&&) = delete;

        ~PlayerIdStates() = default;

        /// @brief Prepares the initials for an application and a score.
        void Enter(
            M20::Applications::EApplicationId applicationId,
            uint32_t score);

        void OnJoystickUp();

        void OnJoystickDown();

        void OnJoystickLeft();

        void OnJoystickRight();

        /// @brief Stores the score with the entered initials.
        void Confirm();

        /// @brief Drops the handed over score without storing it.
        void Cancel();

        [[nodiscard]] M20::Applications::EApplicationId GetApplicationId() const;

        [[nodiscard]] uint32_t GetScore() const;

        [[nodiscard]] std::string_view GetName() const;

        [[nodiscard]] uint8_t GetCursorPosition() const;

    private:
        static constexpr std::string_view CHARACTERS =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 ";

        void StepCharacter(
            int8_t step);

        States& _states;

        M20::ApplicationCommandsResolver _applicationCommandsResolver;

        M20::Applications::EApplicationId _applicationId;

        uint32_t _score;

        std::array<char, NAME_LENGTH> _name;

        uint8_t _cursorPosition;
    };
}
