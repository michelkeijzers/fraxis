// @file IApplicationCommands.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Applications/Application.hpp"

namespace M20
{
    /// @brief Class for application start, pause, resume, stop. 
    /// Inherited by ApplicationsManager, used in menu.
    class IApplicationCommands
    {
    public:
        virtual M20::Applications::Application* GetActiveApplication() = 0;

        [[nodiscard]] virtual bool IsPaused() const = 0;

        virtual void StartApplication(
            M20::Applications::EApplicationId applicationId) = 0;

        virtual void PauseApplication() = 0;

        virtual void ResumeApplication() = 0;

        virtual void StopApplication(
            M20::Applications::EApplicationId applicationId) = 0;

        virtual void SyncNvsSettings() = 0;

        virtual void SyncNvsApplicationsInfo() = 0;
    };
} // namespace M20
