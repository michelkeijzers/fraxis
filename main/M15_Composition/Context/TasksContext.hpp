#pragma once

#include <memory>

namespace M20
{
    class ApplicationsTask;
}
namespace M00::Tasks
{
class SpiTask;
class DiagnosticsTask;
}
using M00::Tasks::SpiTask;
using M00::Tasks::DiagnosticsTask;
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
        std::unique_ptr<M20::ApplicationsTask> applicationsTask,
        std::unique_ptr<SpiTask> spiTask,
        std::unique_ptr<DiagnosticsTask> diagnosticsTask,
        std::unique_ptr<I2sTask> i2sTask);

    M20::ApplicationsTask& GetApplicationsTask();
    
    SpiTask& GetSpiTask();
    
    DiagnosticsTask& GetDiagnosticsTask();
    
    I2sTask& GetI2sTask();

private:
    std::unique_ptr<M20::ApplicationsTask> _applicationsTask;
    
    std::unique_ptr<SpiTask> _spiTask;
    
    std::unique_ptr<DiagnosticsTask> _diagnosticsTask;
    
    std::unique_ptr<I2sTask> _i2sTask;
};
