// @file ApplicationsContext.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ApplicationsContext.hpp"
#include "../../M20_Applications/Applications/Send.hpp"
#include "../../M20_Applications/ApplicationsTask.hpp"
#include "../../M27_Menu/Renderer/Renderer.hpp"
#include "../../M27_Menu/Renderer/StatesRenderer.hpp"

namespace M10::Applications
{
    ApplicationsContext::ApplicationsContext() 
    :
        _task(nullptr)
    {
        // No functionality required.
    }

    ApplicationsContext::~ApplicationsContext() = default;

    void ApplicationsContext::Initialize() 
    {
        _task->Initialize(); 
    }

    M20::ApplicationsTask& ApplicationsContext::GetTask() 
    {
        return *_task; 
    }

    void ApplicationsContext::SetTask(
        std::unique_ptr<M20::ApplicationsTask> task)
    {
        _task = std::move(task);
    }

    M20::Queues::I2cOutputQueueWriter& ApplicationsContext::GetI2cOutputQueueWriter()
    {
        return *_i2cOutputQueueWriter;
    }

    void ApplicationsContext::SetI2cOutputQueueWriter(
        std::unique_ptr<M20::Queues::I2cOutputQueueWriter> i2cOutputQueueWriter)
    {
        _i2cOutputQueueWriter = std::move(i2cOutputQueueWriter);
    }

    M20::Queues::LedStripsQueueWriter& ApplicationsContext::GetLedStripsQueueWriter()
    {
        return *_ledStripsQueueWriter;
    }

    void ApplicationsContext::SetLedStripsQueueWriter(
        std::unique_ptr<M20::Queues::LedStripsQueueWriter> ledStripsQueueWriter)
    {
        _ledStripsQueueWriter = std::move(ledStripsQueueWriter);
    }

    M20::Queues::SevenSegmentsDisplaysQueueWriter& 
        ApplicationsContext::GetSevenSegmentsDisplaysQueueWriter()
    {
        return *_sevenSegmentsDisplaysQueueWriter;
    }

    void ApplicationsContext::SetSevenSegmentsDisplaysQueueWriter(
        std::unique_ptr<M20::Queues::SevenSegmentsDisplaysQueueWriter>
        sevenSegmentsDisplaysQueueWriter)
    {
        _sevenSegmentsDisplaysQueueWriter = std::move(sevenSegmentsDisplaysQueueWriter);
    }

    M20::Applications::Send& ApplicationsContext::GetSend()
    {
        return *_send;
    }

    void ApplicationsContext::SetSend(
        std::unique_ptr<M20::Applications::Send> send)
    {
        _send = std::move(send);
    }

    M20::ApplicationCommandsResolver ApplicationsContext::MakeApplicationCommandsResolver()
    {
        return [this]() -> M20::IApplicationCommands&
        {
            return GetApplicationsManager();
        };
    }

    M20::ApplicationsManager& ApplicationsContext::GetApplicationsManager()
    {
        return *_applicationsManager;
    }

    void ApplicationsContext::SetApplicationsManager(
        std::unique_ptr<M20::ApplicationsManager> applicationsManager)
    {
        _applicationsManager = std::move(applicationsManager);
    }

    M20::Nvs::NvsSettings& ApplicationsContext::GetNvsSettings()
    {
        return *_nvsSettings;
    }

    void ApplicationsContext::SetNvsSettings(
        std::unique_ptr<M20::Nvs::NvsSettings> nvsSettings)
    {
        _nvsSettings = std::move(nvsSettings);
    }

    M27::States::States& ApplicationsContext::GetStates()
    {
        return *_states;
    }

    void ApplicationsContext::SetStates(
        std::unique_ptr<M27::States::States> states)
    {
        _states = std::move(states);
    }

    M27::Renderer::StatesRenderer& ApplicationsContext::GetStatesRenderer()
    {
        return *_statesRenderer;
    }

    void ApplicationsContext::SetStatesRenderer(
        std::unique_ptr<M27::Renderer::StatesRenderer> statesRenderer)
    {
        _statesRenderer = std::move(statesRenderer);
    }

    M27::Renderer::Renderer& ApplicationsContext::GetRenderer()
    {
        return *_renderer;
    }

    void ApplicationsContext::SetRenderer(
        std::unique_ptr<M27::Renderer::Renderer> renderer)
    {
        _renderer = std::move(renderer);
    }

    M27::MenuApplication& ApplicationsContext::GetMenuApplication()
    {
        return *_menuApplication;
    }

    void ApplicationsContext::SetMenuApplication(
        std::unique_ptr<M27::MenuApplication> menuApplication)
    {
        _menuApplication = std::move(menuApplication);
    }
} // namespace M10::Applications
