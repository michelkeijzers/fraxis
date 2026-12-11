#pragma once

#include <memory>

class ApplicationsTask;
class I2cTask;

class TasksContext
{
public:
    /// @brief Do NOT make = default, this causes issues relating to Context class.
    TasksContext();

    TasksContext(
        const TasksContext&) = delete;

    TasksContext& operator=(
        const TasksContext&) = delete;

    TasksContext(
        TasksContext&&) = delete;

    TasksContext& operator=(
        TasksContext&&) = delete;

    /// @brief Do NOT make = default, this causes issues relating to Context class.
    ~TasksContext();

    void Set(
        std::unique_ptr<ApplicationsTask> applicationsTask,
        std::unique_ptr<I2cTask> i2cTask);

    ApplicationsTask& GetApplicationsTask();
    
    I2cTask& GetI2cTask();
    
private:
    std::unique_ptr<ApplicationsTask> _applicationsTask;
    
    std::unique_ptr<I2cTask> _i2cTask;
};
