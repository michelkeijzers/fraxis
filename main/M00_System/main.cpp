// @file main.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#include "Orchestrator.hpp"
#include "../M10_Composition/Context.hpp"
#include "../M10_Composition/EspBuilder.hpp"
#include "../M20_Applications/ApplicationsTask.hpp"

extern "C" void app_main(
    void)
{
    M10::EspBuilder espBuilder;
    M00::Orchestrator orchestrator(espBuilder);
    orchestrator.Initialize();
    orchestrator.StartTasks();
}

#endif // ESP_PLATFORM
