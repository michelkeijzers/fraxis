#pragma once

#include <memory>

class ApplicationsTask;

class ApplicationsContext
{
public:
    ApplicationsContext();

    ~ApplicationsContext();

    void Initialize();

    ApplicationsTask& GetTask();

    void SetTask(
        std::unique_ptr<ApplicationsTask> task);

private:
    std::unique_ptr<ApplicationsTask> _task;
};
