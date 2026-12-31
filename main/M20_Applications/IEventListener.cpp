// @file IEventListener.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "IEventListener.hpp"

namespace M20
{
    void IEventListener::OnInputEvent(
        M30::Types::EInputId,
        Inputs::EInputEvent)
    {
        // No actions required
    }

    void IEventListener::OnSdCardRead()
    {
        // No actions required
    }
} // namespace M20
