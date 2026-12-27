// @file HighscoresStates.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M27::States
{
    class States;

    class HighscoresStates
    {
    public:
        explicit HighscoresStates(
            States& states);

        HighscoresStates(
            const HighscoresStates&) = delete;

        HighscoresStates& operator=(
            const HighscoresStates&) = delete;

        HighscoresStates(
            HighscoresStates&&) = delete;

        HighscoresStates& operator=(
            HighscoresStates&&) = delete;

        ~HighscoresStates() = default;

    private:
        States& _states;
    };
}
