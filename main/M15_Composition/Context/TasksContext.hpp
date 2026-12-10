#pragma once

#include <memory>

class ApplicationsTask;
class SpiTask;
class DiagnosticsTask;
class I2sTask;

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
        std::unique_ptr<SpiTask> spiTask,
        std::unique_ptr<DiagnosticsTask> diagnosticsTask,
        std::unique_ptr<I2sTask> i2sTask);

    ApplicationsTask& GetApplicationsTask();
    
    SpiTask& GetSpiTask();
    
    DiagnosticsTask& GetDiagnosticsTask();
    
    I2sTask& GetI2sTask();

private:
    std::unique_ptr<ApplicationsTask> _applicationsTask;
    
    std::unique_ptr<SpiTask> _spiTask;
    
    std::unique_ptr<DiagnosticsTask> _diagnosticsTask;
    
    std::unique_ptr<I2sTask> _i2sTask;
};
