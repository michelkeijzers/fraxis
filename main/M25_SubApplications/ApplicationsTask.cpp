#include "../M10_Composition/Context.hpp"
#include "../M15_Composition/Context/DomainModelsContext.hpp"
#include "../M80_Services/RandomService/IRandomService.hpp"
#include "../M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include "../M90_Utilities/Log/Log.hpp"
#include "../M90_Utilities/Math/MathUtilities.hpp"
#include "ApplicationsTask.hpp"
#include <cstring>

ApplicationsTask::ApplicationsTask(
    Context& context,
    M80::RandomService::IRandomService& randomService,
    M90::Assert::IAssert& assert,
    M90::Container::IContainerUtilities& containerUtilities,
    M90::Log::ILog& log,
    M90::Math::IMathUtilities& mathUtilities,
    M90::String::IStringUtilities& stringUtilities,
    M90::Time::ITimeUtilities& timeUtilities)
    :
    Task(assert, log),
    _context(context),
    _assert(assert),
    _applicationsManager(
        _context,
        randomService,
        assert,
        containerUtilities,
        mathUtilities,
        stringUtilities,
        timeUtilities),
    _i2sOutputQueue(_context.GetQueues().GetI2sOutputQueue()),
    _i2sOutputQueueWriter(
        assert,
        log,
        stringUtilities,
        _context.GetQueues().GetI2sOutputQueue(),
        _applicationsManager), 
    _spiInputQueue(_context.GetQueues().GetSpiInputQueue()),
    _spiInputQueueReader(
        assert,
        log,
        stringUtilities, 
        _spiInputQueue, 
        _applicationsManager),
    _spiOutputQueue(_context.GetQueues().GetSpiOutputQueue()),
    _spiOutputQueueWriter(
        assert, 
        log,
        stringUtilities, 
        _spiOutputQueue, 
        _applicationsManager),
    _ledStripsQueue(_context.GetLedStripsContext().GetQueue()),
    _ledStripsQueueWriter(assert, log, stringUtilities, _ledStripsQueue, _applicationsManager),
    _queueWriters(
        _i2sOutputQueueWriter, 
        _ledStripsQueueWriter, 
        _spiOutputQueueWriter),
    _nvsSettings(
        _context, 
        assert, 
        log, 
        _applicationsManager, 
        _ledStripsQueueWriter),
    _nvsApplicationsInfo(_context, assert)
{
    _applicationsManager.SetQueueWriters(_queueWriters);
    _applicationsManager.SetNvsSettings(_nvsSettings);
    _applicationsManager.SetNvsApplicationsInfo(_nvsApplicationsInfo);
}

void ApplicationsTask::Initialize()
{
    _applicationsManager.Initialize();
}

void ApplicationsTask::Run()
{
    _nvsSettings.Read();
    _nvsApplicationsInfo.Read();
    
    while (true)
    {
        while (_spiInputQueueReader.HandleMessage())
        {
            // Handle all messages.
        }

        _applicationsManager.Run();
        GetRtosTask().DelayTask(1);
    }
    GetLog().Exit(M30::Types::ETaskId::ApplicationsTask, "ApplicationsTask::Run");
}

/* static */ void ApplicationsTask::TaskEntry(
    void* param) // NOSONAR: ESP32 expects void*
{
    auto& self = *static_cast<ApplicationsTask*>(param);
    self.Run();
}
