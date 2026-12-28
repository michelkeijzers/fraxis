// @file ButtonState.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

namespace M20::IoStates
{
    class ButtonState
    {
    public:
        ButtonState();

        [[nodiscard]] bool GetState() const;

        void SetState(
            bool state);

    private:
        bool _state;
    };
} // namespace M20::IoStates
