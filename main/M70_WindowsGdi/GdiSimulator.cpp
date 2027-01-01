// @file GdiSimulator.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

/// @brief: GdiSimulator.cpp : Defines the entry point for the application.

#include "GdiSimulator.hpp"
#include "windowsx.h"
#include "IGdiMouseInput.hpp"
#include "GdiScreen.hpp"
#include "../M00_System/Orchestrator.hpp"
#include "../M10_Composition/Context.hpp"
#include "../M10_Composition/WindowsBuilder.hpp"
#include "../M20_Applications/ApplicationsTask.hpp"
#include "../M00_System/DeviceSettings.hpp"
#include "../M80_Services/PwmService/IPwmService.hpp"
#include "../M90_Utilities/Log/Log.hpp"
#include "../M90_Utilities/Time/TimeUtilities.hpp"
#include "../M90_Utilities/Time/WindowsHighResolutionTimer.hpp"
#include <thread>

namespace M70
{ 
    class GdiScreen;

    M70::SimulatorContext simulatorContext; // NOSONAR Cannot be made const @todo
}

M70::GdiScreen* _gdiScreen = nullptr;

namespace M90::Assert
{
    class IAssert;
}

static constexpr int MAX_LOADSTRING = 100;

// Global Variables:
HINSTANCE hInst;                                // current instance NOSONAR 
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text NOSONAR 
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name NOSONAR

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int, M70::GdiScreen&, M90::Assert::IAssert&);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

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
    _gdiScreen = new M70::GdiScreen(
        context.GetI2cContext().GetMcp23017DeviceModel(),
        assert);
    
    wcscpy_s(szWindowClass, L"GdiSimulatorWindowClass");
    wcscpy_s(szTitle, L"GDI Simulator");

    MyRegisterClass(hInstance);

    _gdiScreen->SetDeviceModels(
        context.GetI2cContext().GetLcd2004DeviceModel(),
        context.GetI2cContext().GetMcp23017DeviceModel(),
        context.GetLedStripsContext().GetWs28xxDeviceModel(
            M00::DeviceSettings::LED_PANEL_STRIPS_5X72),
        context.GetLedStripsContext().GetWs28xxDeviceModel(
            M00::DeviceSettings::LED_PANEL_MATRIX_PLAYER_1),
        context.GetLedStripsContext().GetWs28xxDeviceModel(
            M00::DeviceSettings::LED_PANEL_MATRIX_PLAYER_2),
        context.GetSevenSegmentsDisplaysContext().GetTm1637DeviceModels());
    _gdiScreen->SetDeviceDrivers(context.GetI2cContext().GetMcp23017DeviceDriver());
    _gdiScreen->SetPwmService(context.GetServices().GetPwm());

    if (!InitInstance(hInstance, nCmdShow, *_gdiScreen, assert))
    {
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
    M70::GdiScreen& gdiScreen,
    M90::Assert::IAssert& assert)
{
    hInst = hInstance; // Store instance handle in our global variable

    //int screenWidth = GetSystemMetrics(SM_CXSCREEN); // NOSONAR possible future use
    //int screenHeight = GetSystemMetrics(SM_CYSCREEN); // NOSONAR possible future use
    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1150, 700, nullptr, nullptr, hInstance, nullptr);
    assert.IsNotNullptr(M30::Types::ETaskId::Windows, hWnd, "hWnd");

    M70::simulatorContext.hWndMain = hWnd;

    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    RECT rc;
    GetClientRect(hWnd,& rc);
    gdiScreen.CreateMemoryDc(hWnd, (uint16_t)(rc.right - rc.left), (uint16_t)(rc.bottom - rc.top));

    UINT_PTR timerResult = 
        SetTimer(hWnd, 1, 17, nullptr);   // Arguments: hWnd, timer id, ms interval, parameters)
    assert.IsNot0(M30::Types::ETaskId::Windows, static_cast<uint32_t>(timerResult), "Timer result");
    return TRUE;
}

static void ProcessWmKeyDown(
    WPARAM wParam,
    M70::GdiScreen& gdiScreen)
{
    using enum M30::Types::EJoystickId;
    using enum M70::Components::GdiAtariJoystick::ESwitchBitNumber;

    switch (wParam)
    {
    case VK_ESCAPE:
        gdiScreen.TriggerSystemButton(true);
        break;

    case VK_UP:
        gdiScreen.TriggerJoystickSwitch(Player1, Up, true);
        break;

    case VK_RIGHT:
        gdiScreen.TriggerJoystickSwitch(Player1, Right, true);
        break;

    case VK_DOWN:
        gdiScreen.TriggerJoystickSwitch(Player1, Down, true);
        break;

    case VK_LEFT:
        gdiScreen.TriggerJoystickSwitch(Player1, Left, true);
        break;

    case VK_SPACE:
        gdiScreen.TriggerJoystickSwitch(Player1, Button, true);
        break;

    case VK_NUMPAD8:
        gdiScreen.TriggerJoystickSwitch(Player2, Up, true);
        break;

    case VK_NUMPAD6:
        gdiScreen.TriggerJoystickSwitch(Player2, Right, true);
        break;

    case VK_NUMPAD2:
        gdiScreen.TriggerJoystickSwitch(Player2, Down, true);
        break;

    case VK_NUMPAD4:
        gdiScreen.TriggerJoystickSwitch(Player2, Left, true);
        break;

    case VK_NUMPAD5:
        gdiScreen.TriggerJoystickSwitch(Player2, Button, true);
        break;

    default:
        // Ignore other keys.
        break;
    }
}

static void ProcessWmKeyUp(
    WPARAM wParam,
    M70::GdiScreen& gdiScreen)
{
    using enum M70::Components::GdiAtariJoystick::ESwitchBitNumber;

    switch (wParam)
    {   // NOSONAR S1677 M30::Types::EJoystickId cannot use using because the values are equal as 
        // GdiAtariJoystick::ESwitchBitNumber;
    case VK_ESCAPE:
        gdiScreen.TriggerSystemButton(false);
        break;  

    case VK_UP:
        gdiScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player1, Up, false);
        break;

    case VK_RIGHT:
        gdiScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player1, Right, false);
        break;

    case VK_DOWN:
        gdiScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player1, Down, false);
        break;

    case VK_LEFT:
        gdiScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player1, Left, false);
        break;

    case VK_SPACE:
        gdiScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player1, Button, false);
        break;

    case VK_NUMPAD8:
        gdiScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player2, Up, false);
        break;

    case VK_NUMPAD6:
        gdiScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player2, Right, false);
        break;

    case VK_NUMPAD2:
        gdiScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player2, Down, false);
        break;

    case VK_NUMPAD4:
        gdiScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player2, Left, false);
        break;

    case VK_NUMPAD5:
        gdiScreen.TriggerJoystickSwitch(M30::Types::EJoystickId::Player2, Button, false);
        break;

    default:
        // Ignore others
        break;
    }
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
        _gdiScreen->Update();
        InvalidateRect(hWnd, nullptr, FALSE);
    }
    break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd,& ps);

        RECT rc;
        GetClientRect(hWnd,& rc);
        BitBlt(hdc, 0, 0, rc.right - rc.left, rc.bottom - rc.top,
            _gdiScreen->GetMemDc(), 0, 0, SRCCOPY);
        EndPaint(hWnd,& ps);
    }
    break;

    case WM_ERASEBKGND:
        return 1; // Prevent flickering by not erasing the background

    case WM_TIMER:
    {
        if (wParam == 1) // Timer Id
        {
            // to prevent updating the LED strips for every LED Strip event which be 
            // hundreds every cycle, only update it when invalidating the GDI screen.
            //_gdiScreen->UpdateLedStrips();    
            _gdiScreen->Update(); /// NOSONAR TODO update everything otherwise enclosure doesn't show 
                                 /// (not sure why)
            InvalidateRect(hWnd, nullptr, FALSE);
        }
    }
    break;

    case WM_DESTROY:
        KillTimer(hWnd, 1);
        PostQuitMessage(0);
        break;

    case M70::WM_LCD2004_UPDATE:
        _gdiScreen->UpdateLcd2004();
        break;

    case M70::WM_MCP23017_OUTPUT_UPDATE:
        _gdiScreen->UpdateMcp23017Output();
        break;

    case M70::WM_TM1637_CENTRAL_PANEL_UPDATE:
        _gdiScreen->UpdateTm1637CentralPanel();
        break;

    case M70::WM_TM1637_PLAYER1_UPDATE:
        _gdiScreen->UpdateTm1637Player1();
        break;

    case M70::WM_TM1637_PLAYER2_UPDATE:
        _gdiScreen->UpdateTm1637Player2();
        break;

    case WM_MOUSEMOVE:
    {
        auto mx = (uint16_t)GET_X_LPARAM(lParam);
        auto my = (uint16_t)GET_Y_LPARAM(lParam);
        _gdiScreen->OnMouseMove(mx, my);
    }
    break;

    case WM_LBUTTONDOWN:
    {
        auto mx = (uint16_t)GET_X_LPARAM(lParam);
        auto my = (uint16_t)GET_Y_LPARAM(lParam);
        _gdiScreen->OnMouseDown(mx, my);
    }
    break;

    case WM_LBUTTONUP:
    {
        auto mx = (uint16_t)GET_X_LPARAM(lParam);
        auto my = (uint16_t)GET_Y_LPARAM(lParam);
        _gdiScreen->OnMouseUp(mx, my);
    }
    break;

    case WM_KEYDOWN:
        ProcessWmKeyDown(wParam, *_gdiScreen);
        break;

    case WM_KEYUP:
        ProcessWmKeyUp(wParam, *_gdiScreen);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }

    return 0;
}
