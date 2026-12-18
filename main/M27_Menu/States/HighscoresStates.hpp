// @file HighscoresStates.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M20
{
    class ApplicationsManager;
}

namespace M27::States
{
    using M20::ApplicationsManager;

    class States;

    class HighscoresStates
    {
    public:
        HighscoresStates(
            States& states,
            ApplicationsManager& applicationsManager);

        HighscoresStates(const HighscoresStates&) = delete;
        HighscoresStates& operator=(const HighscoresStates&) = delete;
        HighscoresStates(HighscoresStates&&) = delete;
        HighscoresStates& operator=(HighscoresStates&&) = delete;

        ~HighscoresStates() = default;

    private:
        States& _states;
        ApplicationsManager& _applicationsManager;
    };
}
