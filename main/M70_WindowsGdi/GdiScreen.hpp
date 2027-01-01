// @file GdiScreen.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IGdiMouseInput.hpp"
#include "Components/GdiButton.hpp"
#include "Components/GdiAtariJoystick.hpp"
#include "Components/GdiLcd2004.hpp"
#include "Components/GdiLed.hpp"
#include "Components/GdiTm1637.hpp"
#include "Components/GdiLedStrips.hpp"
#include "Components/GdiPassiveBuzzer.hpp"
#include "Components/GdiPassiveBuzzerAudio.hpp"
#include "../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModelArray.hpp"
#include <Windows.h>
#include <vector>
#include <memory>

namespace M50::I2c
{
    class IMcp23017DeviceModel;
}

namespace M50::Ws28xx
{
    class IWs28xxDeviceModel;
}

namespace M60::I2c
{
    class IMcp23017DeviceDriver;
}

namespace M80::PwmService
{
    class IPwmService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M70
{
    class GdiScreen
    {
    public:
        GdiScreen(
           M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
           M90::Assert::IAssert& assert);

        ~GdiScreen();

        HWND GetHwnd();

        HDC GetMemDc();

        void SetDeviceModels(
            M50::I2c::ILcd2004DeviceModel& lcd2004DeviceModel,
            M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
            M50::Ws28xx::IWs28xxDeviceModel& ws28xxDeviceModel,
            M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer1DeviceModel,
            M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer2DeviceModel,
            M50::SevenSegmentsDisplays::Tm1637DeviceModelArray& tm1637DeviceModelArray);

        void SetDeviceDrivers(
            M60::I2c::IMcp23017DeviceDriver& mcp23017DeviceDriver);

        void SetPwmService(
            M80::PwmService::IPwmService& pwmService);

        void CreateMemoryDc(
            HWND hwnd,
            uint16_t width,
            uint16_t height);

        void TriggerSystemButton(
            bool state);

        void TriggerJoystickSwitch(
            M30::Types::EJoystickId id,
            Components::GdiAtariJoystick::ESwitchBitNumber switchBitNumber,
            bool state);

        void OnMouseDown(
            uint16_t x,
            uint16_t y);

        void OnMouseMove(
            uint16_t x,
            uint16_t y);

        void OnMouseUp(
            uint16_t x,
            uint16_t y);

        void Update();

        void UpdateLcd2004();

        void UpdateMcp23017Input();

        void UpdateMcp23017Output();

        void UpdateTm1637CentralPanel();

        void UpdateTm1637Player1();

        void UpdateTm1637Player2();

        void UpdateLedStrips();

        void UpdatePassiveBuzzer();

    private:
        M90::Assert::IAssert& _assert;

        void UpdateEnclosure();

        std::vector<IGdiMouseInput*> _gdiMouseInputs;

        Components::GdiButton       _gdiSystemButton;

        Components::GdiAtariJoystick _gdiAtariJoystickPlayer1;

        Components::GdiAtariJoystick _gdiAtariJoystickPlayer2;

        Components::GdiLcd2004      _gdiLcd2004;

        Components::GdiTm1637       _gdiTm1637CentralPanel;

        Components::GdiTm1637       _gdiTm1637Player1;

        Components::GdiTm1637       _gdiTm1637Player2;

        Components::GdiLedStrips    _gdiLedStrips;

        Components::GdiPassiveBuzzer _gdiPassiveBuzzer;

        Components::GdiPassiveBuzzerAudio _gdiPassiveBuzzerAudio;

        Components::GdiLed          _gdiPauseLed;

        Components::GdiLed          _gdiSelectLed;

        Components::GdiLed          _gdiSetupLed;

        Components::GdiLed          _gdiPlayer1Led;

        Components::GdiLed          _gdiPlayer2Led;

        HWND _hwnd;

        HDC _memDC;

        HBITMAP _memBitmap;

        HBRUSH _enclosureBrush;

        uint16_t D(
            uint16_t value) const;
    };
}
