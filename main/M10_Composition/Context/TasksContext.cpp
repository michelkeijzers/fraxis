#include "TasksContext.hpp"
#include "../../M00_System/Tasks/I2cTask.hpp"
#include "../../M20_Applications/ApplicationsTask.hpp"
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
    std::unique_ptr<ApplicationsTask> applicationsTask,
    std::unique_ptr<I2cTask> i2cTask)
{
    _applicationsTask = std::move(applicationsTask);
    _i2cTask = std::move(i2cTask);
}

ApplicationsTask& TasksContext::GetApplicationsTask() 
{
    return *_applicationsTask; 
}

I2cTask& TasksContext::GetI2cTask() 
{ 
    return *_i2cTask; 
}
