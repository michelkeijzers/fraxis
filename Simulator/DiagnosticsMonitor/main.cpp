// @file main.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "MonitorWindow.hpp"

#include <Windows.h>

int WINAPI wWinMain(
    _In_ HINSTANCE instance,
    _In_opt_ HINSTANCE previousInstance,
    _In_ PWSTR commandLine,
    _In_ int showCommand)
{
    UNREFERENCED_PARAMETER(previousInstance);
    UNREFERENCED_PARAMETER(commandLine);

    M78::MonitorWindow window(instance);
    if (!window.Create(showCommand))
    {
        MessageBoxW(
            nullptr,
            L"Cannot create the diagnostics monitor window.",
            L"FRAXIS Diagnostics Monitor",
            MB_OK | MB_ICONERROR);
        return 0;
    }

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}
