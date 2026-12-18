#include "ApplicationsContext.hpp"
#include "../../../M20_Applications/ApplicationsTask.hpp"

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

ApplicationsTask& ApplicationsContext::GetTask()
{
    return *_task;
}

void ApplicationsContext::SetTask(
    std::unique_ptr<ApplicationsTask> task)
{
    _task = std::move(task);
}
