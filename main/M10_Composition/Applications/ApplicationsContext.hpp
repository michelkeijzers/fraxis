// @file ApplicationsContext.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M20_Applications/ApplicationCommandsResolver.hpp"
#include <memory>

namespace M20
{
    class ApplicationsManager;
    class ApplicationsTask;
}

namespace M20::Queues
{
    class I2cOutputQueueWriter;
    class LedStripsQueueWriter;
    class SevenSegmentsDisplaysQueueWriter;
}

namespace M20::Applications
{
    class Send;
}

namespace M20::Nvs
{
    class NvsSettings;
}

namespace M27
{
    class MenuApplication;
}

namespace M27::States
{
    class States;
}

namespace M27::Renderer
{
    class StatesRenderer;
    class Renderer;
}

namespace M10::Applications
{
    class ApplicationsContext
    {
    public:
        ApplicationsContext();

        ~ApplicationsContext();

        void Initialize();

        M20::ApplicationsTask& GetTask();

        void SetTask(
            std::unique_ptr<M20::ApplicationsTask> task);
        
        M20::Queues::I2cOutputQueueWriter& GetI2cOutputQueueWriter();
        
        void SetI2cOutputQueueWriter(
            std::unique_ptr<M20::Queues::I2cOutputQueueWriter>);

        M20::Queues::LedStripsQueueWriter& GetLedStripsQueueWriter();

        void SetLedStripsQueueWriter(
            std::unique_ptr<M20::Queues::LedStripsQueueWriter> ledStripsQueueWriter);

        M20::Queues::SevenSegmentsDisplaysQueueWriter& GetSevenSegmentsDisplaysQueueWriter();

        void SetSevenSegmentsDisplaysQueueWriter(
            std::unique_ptr<M20::Queues::SevenSegmentsDisplaysQueueWriter>
                sevenSegmentsDisplaysQueueWriter);

        M20::Applications::Send& GetSend();

        void SetSend(
            std::unique_ptr<M20::Applications::Send> send);

        M20::ApplicationCommandsResolver MakeApplicationCommandsResolver();

        M20::ApplicationsManager& GetApplicationsManager();

        void SetApplicationsManager(
            std::unique_ptr<M20::ApplicationsManager> applicationsManager);

        M20::Nvs::NvsSettings& GetNvsSettings();

        void SetNvsSettings(
            std::unique_ptr<M20::Nvs::NvsSettings> nvsSettings);

        M27::States::States& GetStates();

        void SetStates(
            std::unique_ptr<M27::States::States> states);

        M27::Renderer::StatesRenderer& GetStatesRenderer();

        void SetStatesRenderer(
            std::unique_ptr<M27::Renderer::StatesRenderer> statesRenderer);

        M27::Renderer::Renderer& GetRenderer();

        void SetRenderer(
            std::unique_ptr<M27::Renderer::Renderer> renderer);

        M27::MenuApplication& GetMenuApplication();

        void SetMenuApplication(
            std::unique_ptr<M27::MenuApplication> menuApplication);

    private:
        std::unique_ptr<M20::ApplicationsTask> _task;

        std::unique_ptr<M20::Queues::I2cOutputQueueWriter> _i2cOutputQueueWriter;

        std::unique_ptr<M20::Queues::LedStripsQueueWriter> _ledStripsQueueWriter;
        
        std::unique_ptr<M20::Queues::SevenSegmentsDisplaysQueueWriter> 
            _sevenSegmentsDisplaysQueueWriter;

        std::unique_ptr<M20::Applications::Send> _send;

        std::unique_ptr<M20::ApplicationsManager> _applicationsManager;

        std::unique_ptr<M20::Nvs::NvsSettings> _nvsSettings;

        std::unique_ptr<M27::States::States> _states;

        std::unique_ptr<M27::Renderer::StatesRenderer> _statesRenderer;

        std::unique_ptr<M27::Renderer::Renderer> _renderer;

        std::unique_ptr<M27::MenuApplication> _menuApplication;
    };
} // namespace M10::Applications
