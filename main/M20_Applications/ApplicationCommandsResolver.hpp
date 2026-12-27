// @file ApplicationCommandsResolver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <functional>

namespace M20
{
    class IApplicationCommands;

    /// Callable that returns the current IApplicationCommands.
    /// Used to defer resolution until the ApplicationsManager exists.
    using ApplicationCommandsResolver = std::function<IApplicationCommands& ()>;
}
