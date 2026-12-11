#pragma once

#include <memory>

class ApplicationsTask;
class I2cTask;
class SpiTask;
class SevenSegmentsDisplaysTask;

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
        std::unique_ptr<I2cTask> i2cTask,
        std::unique_ptr<SpiTask> spiTask,
        std::unique_ptr<SevenSegmentsDisplaysTask> sevenSegmentsDisplaysTask);

    ApplicationsTask& GetApplicationsTask();
    
    I2cTask& GetI2cTask();
    
    SpiTask& GetSpiTask();
    
    SevenSegmentsDisplaysTask& GetSevenSegmentsDisplaysTask();

private:
    std::unique_ptr<ApplicationsTask> _applicationsTask;
    
    std::unique_ptr<I2cTask> _i2cTask;
    
    std::unique_ptr<SpiTask> _spiTask;
    
    std::unique_ptr<SevenSegmentsDisplaysTask> _sevenSegmentsDisplaysTask;
};
