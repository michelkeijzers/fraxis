#pragma once

#include <memory>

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
        std::unique_ptr<I2cTask> i2cTask);

    I2cTask& GetI2cTask();
    
private:
    std::unique_ptr<I2cTask> _i2cTask;
};
