// @file AndroidSimulator.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "AndroidSimulator.hpp"
#include "AndroidAudioOutput.hpp"
#include "AndroidCanvas.hpp"
#include "../M72_SharedSimulator/SimulatorScreen.hpp"
#include "../M00_System/Orchestrator.hpp"
#include "../M00_System/DeviceSettings.hpp"
#include "../M10_Composition/Context.hpp"
#include "../M10_Composition/AndroidBuilder.hpp"
#include "../M80_Services/I2cService/HostI2cService.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include <utility>

namespace M70
{
    AndroidSimulator::AndroidSimulator()
    :
        _builder(nullptr),
        _orchestrator(nullptr),
        _audioOutput(nullptr),
        _canvas(nullptr),
        _screen(nullptr),
        _inputMapper(),
        _tasksStarted(false)
    {
        // No functionality required.
    }

    AndroidSimulator::~AndroidSimulator()
    {
        Shutdown();
    }

    bool AndroidSimulator::Initialize(
        JavaVM* javaVm,
        jobject renderer,
        const std::filesystem::path& storagePath)
    {
        if ((javaVm == nullptr) || (renderer == nullptr))
        {
            return false;
        }
        if (_screen != nullptr)
        {
            return true;
        }
        EnsureEngine(storagePath);

        M10::Context& context = _builder->GetContext();
        M90::Assert::IAssert& assert = context.GetUtilities().GetAssert();

        M80::I2cService::II2cService& i2cService =
            context.GetServices().GetI2c();
        auto* hostI2cService =
            static_cast<M80::I2cService::HostI2cService*>(&i2cService);
        assert.IsNotNullptr(
            M30::Types::ETaskId::System, hostI2cService, "HostI2cService");

        auto audioOutput = std::make_unique<AndroidAudioOutput>();
        auto canvas = std::make_unique<AndroidCanvas>(javaVm, renderer);
        auto screen = std::make_unique<SimulatorScreen>(
            context.GetI2cContext().GetMcp23017DeviceModel(),
            *hostI2cService,
            assert);

        screen->SetAudioOutput(*audioOutput);
        screen->SetDeviceModels(
            context.GetI2cContext().GetLcd2004DeviceModel(),
            context.GetI2cContext().GetMcp23017DeviceModel(),
            context.GetLedStripsContext().GetWs28xxDeviceModel(
                M00::DeviceSettings::LED_PANEL_STRIPS_5X72),
            context.GetLedStripsContext().GetWs28xxDeviceModel(
                M00::DeviceSettings::LED_PANEL_MATRIX_PLAYER_1),
            context.GetLedStripsContext().GetWs28xxDeviceModel(
                M00::DeviceSettings::LED_PANEL_MATRIX_PLAYER_2),
            context.GetSevenSegmentsDisplaysContext().GetTm1637DeviceModels());
        screen->SetDeviceDrivers(
            context.GetI2cContext().GetMcp23017DeviceDriver());
        screen->SetPwmService(context.GetServices().GetPwm());

        _audioOutput = std::move(audioOutput);
        _canvas = std::move(canvas);
        _screen = std::move(screen);
        return true;
    }

    void AndroidSimulator::EnsureEngine(
        const std::filesystem::path& storagePath)
    {
        if (_builder != nullptr)
        {
            return;
        }

        _builder = new M10::AndroidBuilder(storagePath);
        _orchestrator = new M00::Orchestrator(*_builder);
        _orchestrator->Initialize();
    }

    void AndroidSimulator::Start()
    {
        if (_tasksStarted || (_orchestrator == nullptr))
        {
            return;
        }
        _tasksStarted = true;
        _orchestrator->StartTasks();
    }

    void AndroidSimulator::Shutdown()
    {
        _screen.reset();
        _canvas.reset();
        _audioOutput.reset();
    }

    void AndroidSimulator::Render()
    {
        if ((_screen != nullptr) && (_canvas != nullptr))
        {
            _screen->Update(*_canvas);
        }
    }

    void AndroidSimulator::SetViewport(
        int width,
        int height)
    {
        _inputMapper.SetViewport(width, height);
    }

    void AndroidSimulator::OnTouchDown(
        int viewX,
        int viewY)
    {
        HandleTouch(ETouchAction::Down, viewX, viewY);
    }

    void AndroidSimulator::OnTouchMove(
        int viewX,
        int viewY)
    {
        HandleTouch(ETouchAction::Move, viewX, viewY);
    }

    void AndroidSimulator::OnTouchUp(
        int viewX,
        int viewY)
    {
        HandleTouch(ETouchAction::Up, viewX, viewY);
    }

    void AndroidSimulator::HandleTouch(
        ETouchAction action,
        int viewX,
        int viewY)
    {
        if ((_screen == nullptr) || (_canvas == nullptr))
        {
            return;
        }

        uint16_t simulatorX = 0;
        uint16_t simulatorY = 0;
        const bool inside = _inputMapper.MapTouch(
            viewX, viewY, simulatorX, simulatorY);
        if (!inside && (action == ETouchAction::Down))
        {
            return;
        }

        switch (action)
        {
        case ETouchAction::Down:
            _screen->OnMouseDown(simulatorX, simulatorY, *_canvas);
            break;

        case ETouchAction::Move:
            _screen->OnMouseMove(simulatorX, simulatorY, *_canvas);
            break;

        case ETouchAction::Up:
            _screen->OnMouseUp(simulatorX, simulatorY, *_canvas);
            break;
        }
    }

    void AndroidSimulator::OnKeyDown(
        int androidKeyCode)
    {
        if (_screen != nullptr)
        {
            _inputMapper.HandleKeyDown(androidKeyCode, *_screen);
        }
    }

    void AndroidSimulator::OnKeyUp(
        int androidKeyCode)
    {
        if (_screen != nullptr)
        {
            _inputMapper.HandleKeyUp(androidKeyCode, *_screen);
        }
    }
}
