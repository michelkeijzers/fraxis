// @file SimulatorScreen.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IAudioOutput.hpp"
#include "ISimulatorCanvas.hpp"
#include "ISimulatorMcp23017Injector.hpp"
#include "SimulatorTouchRouter.hpp"
#include "Components/SimAtariJoystick.hpp"
#include "Components/SimButton.hpp"
#include "Components/SimLcd2004.hpp"
#include "Components/SimLed.hpp"
#include "Components/SimLedStrips.hpp"
#include "Components/SimPassiveBuzzer.hpp"
#include "Components/SimBuzzerAudio.hpp"
#include "Components/SimTm1637.hpp"
#include "../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModelArray.hpp"
#include <cstdint>

namespace M50::I2c
{
    class ILcd2004DeviceModel;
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
    class SimulatorScreen
    {
    public:
        SimulatorScreen(
            M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
            ISimulatorMcp23017Injector& mcp23017Injector,
            M90::Assert::IAssert& assert);

        ~SimulatorScreen();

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

        void SetAudioOutput(
            IAudioOutput& audioOutput);

        void TriggerSystemButton(
            bool state);

        void TriggerJoystickSwitch(
            M30::Types::EJoystickId id,
            Components::SimAtariJoystick::ESwitchBitNumber switchBitNumber,
            bool state);

        void OnMouseDown(
            uint16_t x,
            uint16_t y,
            ISimulatorCanvas& canvas);

        void OnMouseMove(
            uint16_t x,
            uint16_t y,
            ISimulatorCanvas& canvas);

        void OnMouseUp(
            uint16_t x,
            uint16_t y,
            ISimulatorCanvas& canvas);

        void Update(
            ISimulatorCanvas& canvas);

        void UpdateLcd2004(
            ISimulatorCanvas& canvas);

        void UpdateMcp23017Input(
            ISimulatorCanvas& canvas);

        void UpdateMcp23017Output(
            ISimulatorCanvas& canvas);

        void UpdateTm1637CentralPanel(
            ISimulatorCanvas& canvas);

        void UpdateTm1637Player1(
            ISimulatorCanvas& canvas);

        void UpdateTm1637Player2(
            ISimulatorCanvas& canvas);

        void UpdateLedStrips(
            ISimulatorCanvas& canvas);

        void UpdatePassiveBuzzer(
            ISimulatorCanvas& canvas);

    private:
        M90::Assert::IAssert& _assert;

        void UpdateEnclosure(
            ISimulatorCanvas& canvas);

        SimulatorTouchRouter _touchRouter;

        Components::SimButton _systemButton;

        Components::SimAtariJoystick _atariJoystickPlayer1;

        Components::SimAtariJoystick _atariJoystickPlayer2;

        Components::SimLcd2004 _lcd2004;

        Components::SimTm1637 _tm1637CentralPanel;

        Components::SimTm1637 _tm1637Player1;

        Components::SimTm1637 _tm1637Player2;

        Components::SimLedStrips _ledStrips;

        Components::SimPassiveBuzzer _passiveBuzzer;

        Components::SimBuzzerAudio _passiveBuzzerAudio;

        Components::SimLed _pauseLed;

        Components::SimLed _selectLed;

        Components::SimLed _setupLed;

        Components::SimLed _player1Led;

        Components::SimLed _player2Led;

        uint16_t D(
            uint16_t value) const;
    };
}
