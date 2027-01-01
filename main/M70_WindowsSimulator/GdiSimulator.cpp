// @file GdiSimulator.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

/// @brief: GdiSimulator.cpp : Defines the entry point for the application.

#include "GdiSimulator.hpp"
#include <Windows.h>
#include "windowsx.h"
#include "GdiCanvas.hpp"
#include "WindowsAudioOutput.hpp"
#include "../M72_SharedSimulator/SimulatorScreen.hpp"
#include "../M00_System/Orchestrator.hpp"
#include "../M10_Composition/Context.hpp"
#include "../M10_Composition/WindowsBuilder.hpp"
#include "../M00_System/DeviceSettings.hpp"
#include "../M80_Services/I2cService/HostI2cService.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include "../M90_Utilities/Time/WindowsHighResolutionTimer.hpp"
#include <thread>

namespace
{
    struct SimulatorWindowContext
    {
        M70::SimulatorScreen* screen = nullptr;
        M70::GdiCanvas* canvas = nullptr;
    };

    SimulatorWindowContext gWindowContext;
}

static constexpr int MAX_LOADSTRING = 100;

// Global Variables:
HINSTANCE hInst;                                // current instance NOSONAR
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text NOSONAR
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name NOSONAR

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(
                        HINSTANCE hInstance,
                        int nCmdShow,
                        M70::GdiCanvas& canvas,
                        M70::SimulatorScreen& simulatorScreen,
                        M90::Assert::IAssert& assert);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    M90::Time::WindowsHighResolutionTimer timer;

    M10::WindowsBuilder windowsBuilder;
    M00::Orchestrator orchestrator(windowsBuilder);
    orchestrator.Initialize();
    M10::Context& context = windowsBuilder.GetContext();
    M90::Assert::IAssert& assert = context.GetUtilities().GetAssert();

    M80::I2cService::II2cService& i2cService = context.GetServices().GetI2c();
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-static-cast-downcast)
    auto* hostI2cService =
        static_cast<M80::I2cService::HostI2cService*>(&i2cService);
    assert.IsNotNullptr(
        M30::Types::ETaskId::Windows, hostI2cService, "HostI2cService");

    M70::WindowsAudioOutput audioOutput;
    M70::GdiCanvas canvas;
    M70::SimulatorScreen simulatorScreen(
        context.GetI2cContext().GetMcp23017DeviceModel(),
        *hostI2cService,
        assert);

    gWindowContext.canvas = &canvas;
    gWindowContext.screen = &simulatorScreen;

    wcscpy_s(szWindowClass, L"GdiSimulatorWindowClass");
    wcscpy_s(szTitle, L"GDI Simulator");

    MyRegisterClass(hInstance);

    simulatorScreen.SetAudioOutput(audioOutput);
    simulatorScreen.SetDeviceModels(
        context.GetI2cContext().GetLcd2004DeviceModel(),
        context.GetI2cContext().GetMcp23017DeviceModel(),
        context.GetLedStripsContext().GetWs28xxDeviceModel(
            M00::DeviceSettings::LED_PANEL_STRIPS_5X72),
        context.GetLedStripsContext().GetWs28xxDeviceModel(
            M00::DeviceSettings::LED_PANEL_MATRIX_PLAYER_1),
        context.GetLedStripsContext().GetWs28xxDeviceModel(
            M00::DeviceSettings::LED_PANEL_MATRIX_PLAYER_2),
        context.GetSevenSegmentsDisplaysContext().GetTm1637DeviceModels());
    simulatorScreen.SetDeviceDrivers(context.GetI2cContext().GetMcp23017DeviceDriver());
    simulatorScreen.SetPwmService(context.GetServices().GetPwm());

    if (!InitInstance(
        hInstance, nCmdShow, canvas, simulatorScreen, assert))
    {
        gWindowContext = {};
        return FALSE;
    }

    std::jthread orchestratorThread([&orchestrator]()
    {
        orchestrator.StartTasks();
    });

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    orchestratorThread.join();
    gWindowContext = {};
    return (int)msg.wParam;
}

ATOM MyRegisterClass(
    HINSTANCE hInstance)
{
    WNDCLASSEXW wcex{};
    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = hInstance;

    wcex.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wcex.hIconSm = LoadIcon(nullptr, IDI_APPLICATION);

    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    wcex.lpszMenuName = nullptr;

    wcex.lpszClassName = L"GdiSimulatorWindowClass";

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(
    HINSTANCE hInstance,
    int nCmdShow,
    M70::GdiCanvas& canvas,
    M70::SimulatorScreen& simulatorScreen,
    M90::Assert::IAssert& assert)
{
    hInst = hInstance; // Store instance handle in our global variable

    HWND hWnd = CreateWindowW(
        szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        M70::SIMULATOR_WINDOW_WIDTH, M70::SIMULATOR_WINDOW_HEIGHT,
        nullptr, nullptr, hInstance, nullptr);
    assert.IsNotNullptr(M30::Types::ETaskId::Windows, hWnd, "hWnd");

    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    RECT rc;
    GetClientRect(hWnd, &rc);
    canvas.Create(
        (uint16_t)(rc.right - rc.left),
        (uint16_t)(rc.bottom - rc.top));
    simulatorScreen.Update(canvas);

    UINT_PTR timerResult = SetTimer(
        hWnd,
        M70::SIMULATOR_TIMER_ID,
        M70::SIMULATOR_TIMER_INTERVAL_MS,
        nullptr);   // Arguments: hWnd, timer id, ms interval, parameters)
    assert.IsNot0(
        M30::Types::ETaskId::Windows,
        static_cast<uint32_t>(timerResult),
        "Timer result");
    return TRUE;
}

static void ProcessWmKeyDown(
    WPARAM wParam,
    M70::SimulatorScreen& simulatorScreen)
{
    using enum M30::Types::EJoystickId;
    using enum M70::Components::SimAtariJoystick::ESwitchBitNumber;

    switch (wParam)
    {
    case VK_ESCAPE:
        simulatorScreen.TriggerSystemButton(true);
        break;

    case VK_UP:
        simulatorScreen.TriggerJoystickSwitch(Player1, Up, true);
        break;

    case VK_RIGHT:
        simulatorScreen.TriggerJoystickSwitch(Player1, Right, true);
        break;

    case VK_DOWN:
        simulatorScreen.TriggerJoystickSwitch(Player1, Down, true);
        break;

    case VK_LEFT:
        simulatorScreen.TriggerJoystickSwitch(Player1, Left, true);
        break;

    case VK_SPACE:
        simulatorScreen.TriggerJoystickSwitch(Player1, Button, true);
        break;

    case VK_NUMPAD8:
        simulatorScreen.TriggerJoystickSwitch(Player2, Up, true);
        break;

    case VK_NUMPAD6:
        simulatorScreen.TriggerJoystickSwitch(Player2, Right, true);
        break;

    case VK_NUMPAD2:
        simulatorScreen.TriggerJoystickSwitch(Player2, Down, true);
        break;

    case VK_NUMPAD4:
        simulatorScreen.TriggerJoystickSwitch(Player2, Left, true);
        break;

    case VK_NUMPAD5:
        simulatorScreen.TriggerJoystickSwitch(Player2, Button, true);
        break;

    default:
        // Ignore other keys.
        break;
    }
}

static void ProcessWmKeyUp(
    WPARAM wParam,
    M70::SimulatorScreen& simulatorScreen)
{
    using enum M70::Components::SimAtariJoystick::ESwitchBitNumber;

    switch (wParam)
    {   // NOSONAR S1677 M30::Types::EJoystickId cannot use using because the values are equal as
        // SimAtariJoystick::ESwitchBitNumber;
    case VK_ESCAPE:
        simulatorScreen.TriggerSystemButton(false);
        break;

    case VK_UP:
        simulatorScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player1, Up, false);
        break;

    case VK_RIGHT:
        simulatorScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player1, Right, false);
        break;

    case VK_DOWN:
        simulatorScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player1, Down, false);
        break;

    case VK_LEFT:
        simulatorScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player1, Left, false);
        break;

    case VK_SPACE:
        simulatorScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player1, Button, false);
        break;

    case VK_NUMPAD8:
        simulatorScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player2, Up, false);
        break;

    case VK_NUMPAD6:
        simulatorScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player2, Right, false);
        break;

    case VK_NUMPAD2:
        simulatorScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player2, Down, false);
        break;

    case VK_NUMPAD4:
        simulatorScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player2, Left, false);
        break;

    case VK_NUMPAD5:
        simulatorScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player2, Button, false);
        break;

    default:
        // Ignore others
        break;
    }
}

static bool IsCanvasReady()
{
    return (gWindowContext.screen != nullptr) &&
        (gWindowContext.canvas != nullptr) &&
        (gWindowContext.canvas->GetMemoryDc() != nullptr);
}

LRESULT CALLBACK WndProc(
    HWND hWnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        break;

    case WM_SHOWWINDOW:
        // No action needed.
        break;

        /// NOSONAR TODO Future: resize according to actual window size.
    case WM_SIZE:
    {
        if (IsCanvasReady())
        {
            gWindowContext.screen->Update(*gWindowContext.canvas);
        }
        InvalidateRect(hWnd, nullptr, FALSE);
    }
    break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        if ((gWindowContext.canvas != nullptr) &&
            (gWindowContext.canvas->GetMemoryDc() != nullptr))
        {
            RECT rc;
            GetClientRect(hWnd, &rc);
            BitBlt(
                hdc, 0, 0, rc.right - rc.left, rc.bottom - rc.top,
                gWindowContext.canvas->GetMemoryDc(), 0, 0, SRCCOPY);
        }
        EndPaint(hWnd, &ps);
    }
    break;

    case WM_ERASEBKGND:
        return 1; // Prevent flickering by not erasing the background

    case WM_TIMER:
        if ((wParam == M70::SIMULATOR_TIMER_ID) && IsCanvasReady())
        {
            // The Windows timer redraws the full screen every tick. Service
            // update notifications are not needed on Windows.
            gWindowContext.screen->Update(*gWindowContext.canvas);
            InvalidateRect(hWnd, nullptr, FALSE);
        }
        break;

    case WM_DESTROY:
        KillTimer(hWnd, M70::SIMULATOR_TIMER_ID);
        PostQuitMessage(0);
        break;

    case WM_MOUSEMOVE:
    {
        auto mx = (uint16_t)GET_X_LPARAM(lParam);
        auto my = (uint16_t)GET_Y_LPARAM(lParam);
        if (IsCanvasReady())
        {
            gWindowContext.screen->OnMouseMove(mx, my, *gWindowContext.canvas);
            InvalidateRect(hWnd, nullptr, FALSE);
        }
    }
    break;

    case WM_LBUTTONDOWN:
    {
        auto mx = (uint16_t)GET_X_LPARAM(lParam);
        auto my = (uint16_t)GET_Y_LPARAM(lParam);
        if (IsCanvasReady())
        {
            gWindowContext.screen->OnMouseDown(mx, my, *gWindowContext.canvas);
            InvalidateRect(hWnd, nullptr, FALSE);
        }
    }
    break;

    case WM_LBUTTONUP:
    {
        auto mx = (uint16_t)GET_X_LPARAM(lParam);
        auto my = (uint16_t)GET_Y_LPARAM(lParam);
        if (IsCanvasReady())
        {
            gWindowContext.screen->OnMouseUp(mx, my, *gWindowContext.canvas);
            InvalidateRect(hWnd, nullptr, FALSE);
        }
    }
    break;

    case WM_KEYDOWN:
        if (gWindowContext.screen != nullptr)
        {
            ProcessWmKeyDown(wParam, *gWindowContext.screen);
        }
        break;

    case WM_KEYUP:
        if (gWindowContext.screen != nullptr)
        {
            ProcessWmKeyUp(wParam, *gWindowContext.screen);
        }
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }

    return 0;
}
