#include "TasksContext.hpp"
#include "../../M00_System/Tasks/I2cTask.hpp"
#include "../../M81_RtosServices/RtosTask/RtosTask.hpp"

// Do not make default.
// NOLINTNEXTLINE(modernize-use-equals-default)
TasksContext::TasksContext() // NOSONAR S3490: no isdefault
{
    // No functionality required.
}

// Do not make default.
// NOLINTNEXTLINE(modernize-use-equals-default)
TasksContext::~TasksContext() // NOSONAR S3490: no isdefault
{
    // No functionality required.
}

void TasksContext::Set(
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    std::unique_ptr<I2cTask> i2cTask)
{
    _i2cTask = std::move(i2cTask);
}

I2cTask& TasksContext::GetI2cTask() 
{ 
    return *_i2cTask; 
}
