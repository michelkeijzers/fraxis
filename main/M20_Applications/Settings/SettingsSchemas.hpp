// @file SettingsSchemas.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "SettingsModel.hpp"
#include "../Applications/ApplicationIds.hpp"

namespace M20::Settings::SettingsSchemas
{
    /// @brief Returns the settings schema of an application.
    /// The schema is defined in firmware. Applications without settings
    /// get an empty schema.
    [[nodiscard]] const SettingsSchema& Get(
        M20::Applications::EApplicationId applicationId);
} // namespace M20::Settings::SettingsSchemas
