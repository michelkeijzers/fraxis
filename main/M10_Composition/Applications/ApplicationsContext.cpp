// @file ApplicationsContext.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ApplicationsContext.hpp"
#include "../../M20_Applications/ApplicationsTask.hpp"

namespace M10::Applications
{
    ApplicationsContext::ApplicationsContext() : _task(nullptr)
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

    void ApplicationsContext::SetTask(std::unique_ptr<M20::ApplicationsTask> task)
    {
        _task = std::move(task);
    }
} // namespace M10::Applications
