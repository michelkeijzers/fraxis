// @file SimulatorScreen.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SimulatorScreen.hpp"
#include "../M00_System/DeviceSettings.hpp"
#include "../M30_Messages/Types.hpp"
#include "../M40_DomainModels/LedStrips/LedStripsDomainModel.hpp"
#include "../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../M90_Utilities/Assert/Assert.hpp"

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

    SimulatorScreen::SimulatorScreen(
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
        ISimulatorMcp23017Injector& mcp23017Injector,
        M90::Assert::IAssert& assert)
    :
        _assert(assert),
        _touchRouter(),
        _systemButton(
            mcp23017DeviceModel,
            mcp23017Injector,
            "SYSTEM",
            M00::DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON,
            D(SYSTEM_BUTTON_X), D(SYSTEM_BUTTON_Y)),

        _atariJoystickPlayer1(
            mcp23017DeviceModel,
            mcp23017Injector,
            M30::Types::EJoystickId::Player1,
            Components::SimAtariJoystick::BitNumbers
            {
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_UP,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON
            },
            D(JOYSTICK_PLAYER_1_X), D(JOYSTICK_PLAYER_1_Y)),

        _atariJoystickPlayer2(
            mcp23017DeviceModel,
            mcp23017Injector,
            M30::Types::EJoystickId::Player2,
            Components::SimAtariJoystick::BitNumbers
            {
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON,
            },
            D(JOYSTICK_PLAYER_2_X),
            D(JOYSTICK_PLAYER_2_Y)),
        _lcd2004(
            D(LCD2004_DISPLAY_X),
            D(LCD2004_DISPLAY_Y)),
        _tm1637CentralPanel(
            true,
            D(SEVEN_DIGITS_DISPLAY_CENTRAL_PANEL_X),
            D(SEVEN_DIGITS_DISPLAY_CENTRAL_PANEL_Y)),
        _tm1637Player1(
            false, D(SEVEN_DIGITS_DISPLAY_PLAYER1_X),
            D(SEVEN_DIGITS_DISPLAY_PLAYER1_Y)),
        _tm1637Player2(false, D(SEVEN_DIGITS_DISPLAY_PLAYER2_X),
            D(SEVEN_DIGITS_DISPLAY_PLAYER2_Y)),
        _ledStrips(
            D(LED_STRIPS_X),
            D(LED_STRIPS_Y),
            D(LED_MATRIX_PLAYER_1_X),
            D(LED_MATRIX_PLAYER_1_Y),
            D(LED_MATRIX_PLAYER_2_X),
            D(LED_MATRIX_PLAYER_2_Y)),
        _passiveBuzzer(
            D(PASSIVE_BUZZER_X),
            D(PASSIVE_BUZZER_Y)),
        _passiveBuzzerAudio(),
        _pauseLed(
            assert,
            "Pause",
            Components::SimLed::EColor::Green,
            M00::DeviceSettings::MCP23017_BIT_PAUSE_LED,
            PAUSE_LED_X,
            PAUSE_LED_Y),
        _selectLed(
            assert,
            "Select",
            Components::SimLed::EColor::Green,
            M00::DeviceSettings::MCP23017_BIT_SELECT_LED,
            SELECT_LED_X,
            SELECT_LED_Y),
        _setupLed(
            assert,
            "Setup",
            Components::SimLed::EColor::Green,
            M00::DeviceSettings::MCP23017_BIT_SETUP_LED,
            SETUP_LED_X,
            SETUP_LED_Y),
        _player1Led(
            assert,
            "Player1",
            Components::SimLed::EColor::Green,
            M00::DeviceSettings::MCP23017_BIT_PLAYER_1_LED,
            PLAYER_1_LED_X,
            PLAYER_1_LED_Y),
        _player2Led(
            assert,
            "Player2",
            Components::SimLed::EColor::Green,
            M00::DeviceSettings::MCP23017_BIT_PLAYER_2_LED,
            PLAYER_2_LED_X,
            PLAYER_2_LED_Y)
    {
        _touchRouter.Add(_systemButton);
        _touchRouter.Add(_atariJoystickPlayer1);
        _touchRouter.Add(_atariJoystickPlayer2);
    }

    SimulatorScreen::~SimulatorScreen() = default;

    void SimulatorScreen::SetDeviceModels(
        M50::I2c::ILcd2004DeviceModel& lcd2004DeviceModel,
        M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
        M50::Ws28xx::IWs28xxDeviceModel& ws28xxDeviceModel,
        M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer1DeviceModel,
        M50::Ws28xx::IWs28xxDeviceModel& matrixPlayer2DeviceModel,
        M50::SevenSegmentsDisplays::Tm1637DeviceModelArray& tm1637DeviceModelArray)
    {
        _lcd2004.SetDeviceModel(lcd2004DeviceModel);
        _ledStrips.SetDeviceModels(
            ws28xxDeviceModel,
            matrixPlayer1DeviceModel,
            matrixPlayer2DeviceModel);
        _pauseLed.SetDeviceModel(mcp23017DeviceModel);
        _selectLed.SetDeviceModel(mcp23017DeviceModel);
        _setupLed.SetDeviceModel(mcp23017DeviceModel);
        _player1Led.SetDeviceModel(mcp23017DeviceModel);
        _player2Led.SetDeviceModel(mcp23017DeviceModel);
        _tm1637CentralPanel.SetDeviceModel(
            *tm1637DeviceModelArray[static_cast<uint8_t>(M30::Types::ETm1637Id::CentralPanel)]);
        _tm1637Player1.SetDeviceModel(
            *tm1637DeviceModelArray[static_cast<uint8_t>(M30::Types::ETm1637Id::Player1)]);
        _tm1637Player2.SetDeviceModel(
            *tm1637DeviceModelArray[static_cast<uint8_t>(M30::Types::ETm1637Id::Player2)]);
    }

    void SimulatorScreen::SetDeviceDrivers(
        M60::I2c::IMcp23017DeviceDriver& mcp23017DeviceDriver)
    {
        _atariJoystickPlayer1.SetDeviceDriver(mcp23017DeviceDriver);
        _atariJoystickPlayer2.SetDeviceDriver(mcp23017DeviceDriver);
        _systemButton.SetDeviceDriver(mcp23017DeviceDriver);
    }

    void SimulatorScreen::SetPwmService(
        M80::PwmService::IPwmService& pwmService)
    {
        _passiveBuzzer.SetPwmService(pwmService);
        _passiveBuzzerAudio.SetPwmService(pwmService);
    }

    void SimulatorScreen::SetAudioOutput(
        IAudioOutput& audioOutput)
    {
        _passiveBuzzerAudio.SetAudioOutput(audioOutput);
    }

    void SimulatorScreen::TriggerSystemButton(
        bool state)
    {
        _systemButton.TriggerState(state);
    }

    void SimulatorScreen::TriggerJoystickSwitch(
        M30::Types::EJoystickId id,
        Components::SimAtariJoystick::ESwitchBitNumber switchBitNumber,
        bool state)
    {
        Components::SimAtariJoystick* joystick = nullptr;
        switch (id)
        {
        case M30::Types::EJoystickId::Player1:
            joystick = &_atariJoystickPlayer1;
            break;

        case M30::Types::EJoystickId::Player2:
            joystick = &_atariJoystickPlayer2;
            break;

        default:
            _assert.Fail(M30::Types::ETaskId::Windows, "Illegal joystick");
            return;
        }
        joystick->TriggerSwitch(switchBitNumber, state);
    }

    uint16_t SimulatorScreen::D(
        uint16_t value) const
    {
        return value * 2;
    }

    void SimulatorScreen::OnMouseDown(
        uint16_t x,
        uint16_t y,
        ISimulatorCanvas& canvas)
    {
        _touchRouter.OnMouseDown(x, y, canvas);
    }

    void SimulatorScreen::OnMouseMove(
        uint16_t x,
        uint16_t y,
        ISimulatorCanvas& canvas)
    {
        _touchRouter.OnMouseMove(x, y, canvas);
    }

    void SimulatorScreen::OnMouseUp(
        uint16_t x,
        uint16_t y,
        ISimulatorCanvas& canvas)
    {
        _touchRouter.OnMouseUp(x, y, canvas);
    }

    /// @brief Update entire screen.
    /// Update everything is needed to make sure that parts are not only updated when they get an update
    /// due to a service notification.
    void SimulatorScreen::Update(
        ISimulatorCanvas& canvas)
    {
        UpdateEnclosure(canvas);
        UpdateLcd2004(canvas);
        UpdateMcp23017Input(canvas);
        UpdateMcp23017Output(canvas);
        UpdateTm1637CentralPanel(canvas);
        UpdateTm1637Player1(canvas);
        UpdateTm1637Player2(canvas);
        UpdateLedStrips(canvas);
        UpdatePassiveBuzzer(canvas);
    }

    void SimulatorScreen::UpdateEnclosure(
        ISimulatorCanvas& canvas)
    {
        canvas.FillRect(
            D(DEVICE_X),
            D(DEVICE_Y),
            D(DEVICE_X + DEVICE_LENGTH),
            D(DEVICE_Y + DEVICE_WIDTH),
            MakeColor(100, 100, 100));
        canvas.DrawText(
            D(350),
            D(50),
            "FRAXIS",
            ESimulatorFont::Default,
            MakeColor(100, 0, 0));
    }

    void SimulatorScreen::UpdateLcd2004(
        ISimulatorCanvas& canvas)
    {
        _lcd2004.Update(canvas);
    }

    void SimulatorScreen::UpdateMcp23017Input(
        ISimulatorCanvas& canvas)
    {
        _touchRouter.Update(canvas);
    }

    void SimulatorScreen::UpdateMcp23017Output(
        ISimulatorCanvas& canvas)
    {
        _pauseLed.Update(canvas);
        _selectLed.Update(canvas);
        _setupLed.Update(canvas);
        _player1Led.Update(canvas);
        _player2Led.Update(canvas);
    }

    void SimulatorScreen::UpdateTm1637CentralPanel(
        ISimulatorCanvas& canvas)
    {
        _tm1637CentralPanel.Update(canvas);
    }

    void SimulatorScreen::UpdateTm1637Player1(
        ISimulatorCanvas& canvas)
    {
        _tm1637Player1.Update(canvas);
    }

    void SimulatorScreen::UpdateTm1637Player2(
        ISimulatorCanvas& canvas)
    {
        _tm1637Player2.Update(canvas);
    }

    void SimulatorScreen::UpdateLedStrips(
        ISimulatorCanvas& canvas)
    {
        _ledStrips.Update(canvas);
    }

    void SimulatorScreen::UpdatePassiveBuzzer(
        ISimulatorCanvas& canvas)
    {
        _passiveBuzzerAudio.Update();
        _passiveBuzzer.Update(canvas);
    }
}
