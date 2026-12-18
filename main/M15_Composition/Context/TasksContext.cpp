#include "TasksContext.hpp"
#include "../../M00_System/Tasks/SpiTask.hpp"
#include "../../M00_System/Tasks/LedStripsTask.hpp"
#include "../../M00_System/Tasks/DiagnosticsTask.hpp"
#include "../../M00_System/Tasks/I2sTask.hpp"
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
    std::unique_ptr<M20::ApplicationsTask> applicationsTask,
    std::unique_ptr<SpiTask> spiTask,
    std::unique_ptr<DiagnosticsTask> diagnosticsTask,
    std::unique_ptr<I2sTask> i2sTask)
{
    _applicationsTask = std::move(applicationsTask);
    _spiTask = std::move(spiTask);
    _diagnosticsTask = std::move(diagnosticsTask);
    _i2sTask = std::move(i2sTask);
}

M20::ApplicationsTask& TasksContext::GetApplicationsTask()
{
    return *_applicationsTask; 
}

SpiTask& TasksContext::GetSpiTask() 
{
    return *_spiTask; 
}

DiagnosticsTask& TasksContext::GetDiagnosticsTask() 
{
    return *_diagnosticsTask; 
}

I2sTask& TasksContext::GetI2sTask()
{
    return *_i2sTask;
}
