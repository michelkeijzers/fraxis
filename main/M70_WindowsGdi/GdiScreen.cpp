// @file GdiScreen.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "GdiScreen.hpp"
#include "Components/GdiAtariJoystick.hpp"
#include "Components/GdiLcd2004.hpp"
#include "../M00_System/DeviceSettings.hpp"
#include "../M30_Messages/Types.hpp"
#include "../M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../M90_Utilities/Assert/Assert.hpp"
#include <Windows.h>

namespace M90::Assert
{
    class IAssert;
}

namespace M70
{
    const int DEVICE_X = 10;
    const int DEVICE_Y = 10;
    const int DEVICE_LENGTH = 550;
    const int DEVICE_WIDTH = 180;

    const int SYSTEM_BUTTON_X = DEVICE_X + 420;
    const int SYSTEM_BUTTON_Y = DEVICE_Y + 40;

    const int JOYSTICK_PLAYER_1_X = DEVICE_X + 50;
    const int JOYSTICK_PLAYER_1_Y = DEVICE_Y + 180;
    const int JOYSTICK_PLAYER_2_X = DEVICE_X + 440;
    const int JOYSTICK_PLAYER_2_Y = DEVICE_Y + 180;

    const int LCD2004_DISPLAY_X = DEVICE_X + 220;
    const int LCD2004_DISPLAY_Y = DEVICE_Y + 10;

    const int PAUSE_LED_X = DEVICE_X + 160;
    const int PAUSE_LED_Y = DEVICE_Y + 100;
    const int SELECT_LED_X = DEVICE_X + 260;
    const int SELECT_LED_Y = DEVICE_Y + 100;
    const int SETUP_LED_X = DEVICE_X + 360;
    const int SETUP_LED_Y = DEVICE_Y + 100;
    const int PLAYER_1_LED_X = DEVICE_X + 200;
    const int PLAYER_1_LED_Y = DEVICE_Y + 50;
    const int PLAYER_2_LED_X = DEVICE_X + 800;
    const int PLAYER_2_LED_Y = DEVICE_Y + 50;

    const int SEVEN_DIGITS_DISPLAY_CENTRAL_PANEL_X = DEVICE_X + 160;
    const int SEVEN_DIGITS_DISPLAY_CENTRAL_PANEL_Y = DEVICE_Y + 10;
    const int SEVEN_DIGITS_DISPLAY_PLAYER1_X = DEVICE_X + 10;
    const int SEVEN_DIGITS_DISPLAY_PLAYER1_Y = DEVICE_Y + 10;
    const int SEVEN_DIGITS_DISPLAY_PLAYER2_X = DEVICE_X + 450;
    const int SEVEN_DIGITS_DISPLAY_PLAYER2_Y = DEVICE_Y + 10;

    const int LED_STRIPS_X = DEVICE_X + 20;
    const int LED_STRIPS_Y = DEVICE_Y + 70;

    const int LED_MATRIX_PLAYER_1_X = DEVICE_X + 160;
    const int LED_MATRIX_PLAYER_1_Y = DEVICE_Y + 190;
    const int LED_MATRIX_PLAYER_2_X = DEVICE_X + 340;
    const int LED_MATRIX_PLAYER_2_Y = DEVICE_Y + 190;

    const int PASSIVE_BUZZER_X = DEVICE_X + 340;
    const int PASSIVE_BUZZER_Y = DEVICE_Y + 20;

    GdiScreen::GdiScreen(
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
        M90::Assert::IAssert& assert)
    :
        _assert(assert),
        _gdiSystemButton(
            mcp23017DeviceModel, 
            assert,
            "SYSTEM", 
            M00::DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON,
            D(SYSTEM_BUTTON_X), D(SYSTEM_BUTTON_Y)),

        _gdiAtariJoystickPlayer1(
            mcp23017DeviceModel,
            assert,
            *this,
            M30::Types::EJoystickId::Player1,
            Components::GdiAtariJoystick::BitNumbers
            {
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_UP,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON
            },
            D(JOYSTICK_PLAYER_1_X), D(JOYSTICK_PLAYER_1_Y)),

        _gdiAtariJoystickPlayer2(
            mcp23017DeviceModel,
            assert,
            *this,
            M30::Types::EJoystickId::Player2,
            Components::GdiAtariJoystick::BitNumbers
            {
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON,
            },
            D(JOYSTICK_PLAYER_2_X), 
            D(JOYSTICK_PLAYER_2_Y)),
            _gdiLcd2004(
                D(LCD2004_DISPLAY_X), 
                D(LCD2004_DISPLAY_Y)),
            _gdiTm1637CentralPanel(
                true, 
                D(SEVEN_DIGITS_DISPLAY_CENTRAL_PANEL_X),
                D(SEVEN_DIGITS_DISPLAY_CENTRAL_PANEL_Y)),
            _gdiTm1637Player1(
                false, D(SEVEN_DIGITS_DISPLAY_PLAYER1_X),
                D(SEVEN_DIGITS_DISPLAY_PLAYER1_Y)),
            _gdiTm1637Player2(false, D(SEVEN_DIGITS_DISPLAY_PLAYER2_X),
                D(SEVEN_DIGITS_DISPLAY_PLAYER2_Y)),
            _gdiLedStrips(
                D(LED_STRIPS_X),
                D(LED_STRIPS_Y),
                D(LED_MATRIX_PLAYER_1_X),
                D(LED_MATRIX_PLAYER_1_Y),
                D(LED_MATRIX_PLAYER_2_X),
                D(LED_MATRIX_PLAYER_2_Y)),
            _gdiPassiveBuzzer(
                D(PASSIVE_BUZZER_X),
                D(PASSIVE_BUZZER_Y)),
            _gdiPassiveBuzzerAudio(),
            _gdiPauseLed(
                assert,
                "Pause", 
                Components::GdiLed::EColor::Green, 
                M00::DeviceSettings::MCP23017_BIT_PAUSE_LED,
                PAUSE_LED_X, 
                PAUSE_LED_Y),
            _gdiSelectLed(
                assert,
                "Select", 
                M70::Components::GdiLed::EColor::Green, 
                M00::DeviceSettings::MCP23017_BIT_SELECT_LED,
                SELECT_LED_X, 
                SELECT_LED_Y),
            _gdiSetupLed(
                assert,
                "Setup", 
                M70::Components::GdiLed::EColor::Green, 
                M00::DeviceSettings::MCP23017_BIT_SETUP_LED,
                SETUP_LED_X, 
                SETUP_LED_Y),
            _gdiPlayer1Led(
                assert,
                "Player1", 
                M70::Components::GdiLed::EColor::Green,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_LED,
                PLAYER_1_LED_X, 
                PLAYER_1_LED_Y),
            _gdiPlayer2Led(
                assert,
                "Player2", 
                M70::Components::GdiLed::EColor::Green,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_LED,
                PLAYER_2_LED_X, 
                PLAYER_2_LED_Y),
            _hwnd(nullptr),
            _memDC(nullptr),
            _memBitmap(nullptr)
{
        _enclosureBrush = CreateSolidBrush(RGB(100, 100, 100));
        _gdiMouseInputs.emplace_back(&_gdiSystemButton);
        _gdiMouseInputs.emplace_back(&_gdiAtariJoystickPlayer1);
        _gdiMouseInputs.emplace_back(&_gdiAtariJoystickPlayer2);
    }

    GdiScreen::~GdiScreen()
    {
        DeleteObject(_enclosureBrush);
    }

    void GdiScreen::SetDeviceModels(
        M50::I2c::ILcd2004DeviceModel& lcd2004DeviceModel,
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
        M50::Ws28xx::IWs28xxDeviceModel& ws28xxDeviceModel,
        M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer1DeviceModel,
        M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer2DeviceModel,
        M50::SevenSegmentsDisplays::Tm1637DeviceModelArray& tm1637DeviceModelArray)
    {
        _gdiLcd2004.SetDeviceModel(lcd2004DeviceModel);
        _gdiLedStrips.SetDeviceModels(
            ws28xxDeviceModel,
            matrixPlayer1DeviceModel,
            matrixPlayer2DeviceModel);
        _gdiPauseLed.SetDeviceModel(mcp23017DeviceModel);
        _gdiSelectLed.SetDeviceModel(mcp23017DeviceModel);
        _gdiSetupLed.SetDeviceModel(mcp23017DeviceModel);
        _gdiPlayer1Led.SetDeviceModel(mcp23017DeviceModel);
        _gdiPlayer2Led.SetDeviceModel(mcp23017DeviceModel);
        _gdiTm1637CentralPanel.SetDeviceModel(
            *tm1637DeviceModelArray[static_cast<uint8_t>(M30::Types::ETm1637Id::CentralPanel)]);
        _gdiTm1637Player1.SetDeviceModel(
            *tm1637DeviceModelArray[static_cast<uint8_t>(M30::Types::ETm1637Id::Player1)]);
        _gdiTm1637Player2.SetDeviceModel(
            *tm1637DeviceModelArray[static_cast<uint8_t>(M30::Types::ETm1637Id::Player2)]);

    }

    void GdiScreen::SetDeviceDrivers(
        M60::I2c::IMcp23017DeviceDriver& mcp23017DeviceDriver)
    {
        _gdiAtariJoystickPlayer1.SetDeviceDriver(mcp23017DeviceDriver);
        _gdiAtariJoystickPlayer2.SetDeviceDriver(mcp23017DeviceDriver);
        _gdiSystemButton.SetDeviceDriver(mcp23017DeviceDriver);
    }

    void GdiScreen::SetPwmService(
        M80::PwmService::IPwmService& pwmService)
    {
        _gdiPassiveBuzzer.SetPwmService(pwmService);
        _gdiPassiveBuzzerAudio.SetPwmService(pwmService);
    }

    void GdiScreen::TriggerSystemButton(
        bool state)
    {
        _gdiSystemButton.TriggerState(state);
    }

    void GdiScreen::TriggerJoystickSwitch(
        M30::Types::EJoystickId id,
        Components::GdiAtariJoystick::ESwitchBitNumber switchBitNumber,
        bool state)
    {
        Components::GdiAtariJoystick* joystick = nullptr;
        switch (id)
        {
        case  M30::Types::EJoystickId::Player1:
            joystick = &_gdiAtariJoystickPlayer1;
            break;

        case M30::Types::EJoystickId::Player2:
            joystick = &_gdiAtariJoystickPlayer2;
            break;

        default:
            _assert.Fail(M30::Types::ETaskId::Windows, "Illegal joystick");
        }
        joystick->TriggerSwitch(switchBitNumber, state);
    }

    uint16_t GdiScreen::D(
        uint16_t value)  const
    {
        return value * 2;
    }

    HWND GdiScreen::GetHwnd()
    {
        return _hwnd;
    }

    HDC GdiScreen::GetMemDc()
    {
        return _memDC;
    }

    void GdiScreen::CreateMemoryDc(
        HWND hwnd,
        uint16_t width,
        uint16_t height)
    {
        _hwnd = hwnd;

        if (_memBitmap)
        {
            DeleteObject(_memBitmap);
            _memBitmap = nullptr;
        }

        if (_memDC)
        {
            DeleteDC(_memDC);
            _memDC = nullptr;
        }

        HDC screenDC = GetDC(nullptr);
        _memDC = CreateCompatibleDC(screenDC);
        _memBitmap = CreateCompatibleBitmap(screenDC, width, height);
        SelectObject(_memDC, _memBitmap);
        ReleaseDC(nullptr, screenDC);
    }

    void GdiScreen::OnMouseDown(
        uint16_t x,
        uint16_t y)
    {
        for (auto& mouseInput : _gdiMouseInputs)
        {
            mouseInput->OnMouseDown(x, y);
            mouseInput->Update(&_memDC);
        }
    }

    void GdiScreen::OnMouseMove(
        uint16_t x,
        uint16_t y)
    {
        for (auto& mouseInput : _gdiMouseInputs)
        {
            mouseInput->OnMouseMove(x, y);
            mouseInput->Update(&_memDC);
        }
    }

    void GdiScreen::OnMouseUp(
        uint16_t x,
        uint16_t y)
    {
        for (auto& mouseInput : _gdiMouseInputs)
        {
            mouseInput->OnMouseUp(x, y);
            mouseInput->Update(&_memDC);
        }
    }

    /// @brief Update entire screen.
    /// Update everything is needed to make sure that parts are not only updated when they get an update 
    /// due to a WM_... message.
    void GdiScreen::Update()
    {
        UpdateEnclosure();
        UpdateLcd2004();
        UpdateMcp23017Input();
        UpdateMcp23017Output();
        UpdateTm1637CentralPanel();
        UpdateTm1637Player1();
        UpdateTm1637Player2();
        UpdateLedStrips();
        UpdatePassiveBuzzer();
    }

    void GdiScreen::UpdateEnclosure()
    {
        RECT rect = { D(DEVICE_X), D(DEVICE_Y),
            D(DEVICE_X + DEVICE_LENGTH), D(DEVICE_Y + DEVICE_WIDTH) };
        FillRect(_memDC,& rect, _enclosureBrush);
        auto oldBrush = (HBRUSH)SelectObject(_memDC, _enclosureBrush);
        SetTextColor(_memDC, RGB(100, 0, 0));
        TextOutW(_memDC, D(350), D(50), L"FRAXIS", (int)wcslen(L"FRAXIS"));
        SelectObject(_memDC, oldBrush);
    }

    void GdiScreen::UpdateLcd2004()
    {
        _gdiLcd2004.Update(&_memDC);
    }

    void GdiScreen::UpdateMcp23017Input()
    {
        for (const auto& mouseInput : _gdiMouseInputs)
        {
            mouseInput->Update(&_memDC);
        }
    }

    void GdiScreen::UpdateMcp23017Output()
    {
        _gdiPauseLed.Update(&_memDC);
        _gdiSelectLed.Update(&_memDC);
        _gdiSetupLed.Update(&_memDC);
        _gdiPlayer1Led.Update(&_memDC);
        _gdiPlayer2Led.Update(&_memDC);
    }

    void GdiScreen::UpdateTm1637CentralPanel()
    {
        _gdiTm1637CentralPanel.Update(&_memDC);
    }

    void GdiScreen::UpdateTm1637Player1()
    {
        _gdiTm1637Player1.Update(&_memDC);
    }

    void GdiScreen::UpdateTm1637Player2()
    {
        _gdiTm1637Player2.Update(&_memDC);
    }

    void GdiScreen::UpdateLedStrips()
    {
        _gdiLedStrips.Update(&_memDC);
    }

    void GdiScreen::UpdatePassiveBuzzer()
    {
        _gdiPassiveBuzzerAudio.Update();
        _gdiPassiveBuzzer.Update(&_memDC);
    }
}
