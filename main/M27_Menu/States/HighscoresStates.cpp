// @file HighscoresStates.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "HighscoresStates.hpp"
#include "../../M20_Applications/Applications/Application.hpp"
#include <cstdint>

namespace M27::States
{
    HighscoresStates::HighscoresStates(
        States& states)
    :
        _states(states)
    {
        // No functionality required.
    }
}
