#include "PassiveBuzzer.hpp"
#include "../../M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.hpp" 

namespace M40::PassiveBuzzer
{
    PassiveBuzzer::PassiveBuzzer(
        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel &passiveBuzzerDeviceModel,
        M50::IDeviceModel &deviceModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    :
        DomainModel(deviceModel, assert, log),
        _passiveBuzzerDeviceModel(passiveBuzzerDeviceModel),
        _frequency(0),
        _isPlaying(false)
    {
        // No functionality required.
    }

    void PassiveBuzzer::SetFrequency(
        uint32_t frequency)
    {
        _frequency = frequency;
    }

    uint32_t PassiveBuzzer::GetFrequency() const
    {
        return _frequency;
    }

    void PassiveBuzzer::Start()
    {
        _isPlaying = true;
    }

    void PassiveBuzzer::Stop()
    {
        _isPlaying = false;
    }

    bool PassiveBuzzer::IsPlaying() const
    {
        return _isPlaying;
    }

    M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& PassiveBuzzer::GetPassiveBuzzerDeviceModel()
    {
        return _passiveBuzzerDeviceModel;
    }
}
