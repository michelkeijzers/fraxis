#pragma once

#include "../DomainModel.hpp"
#include "../../M30_Messages/Types.hpp"
#include <cstdint>

namespace M50::PassiveBuzzer
{
    class IPassiveBuzzerDeviceModel;
}

namespace M40::PassiveBuzzer
{
    class PassiveBuzzer : public DomainModel
    {
    public:
        PassiveBuzzer(
            M50::PassiveBuzzer::IPassiveBuzzerDeviceModel &passiveBuzzerDeviceModel,
            M50::IDeviceModel &deviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        PassiveBuzzer(
            const PassiveBuzzer&) = delete;

        PassiveBuzzer& operator=(
            const PassiveBuzzer&) = delete;

        PassiveBuzzer(
            PassiveBuzzer&&) = delete;

        PassiveBuzzer& operator=(
            PassiveBuzzer&&) = delete;

        ~PassiveBuzzer() override = default;

        void SetFrequency(
            uint32_t frequency);

        [[nodiscard]] uint32_t GetFrequency() const;

        void Start();

        void Stop();

        [[nodiscard]] bool IsPlaying() const;

        [[nodiscard]] M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& GetPassiveBuzzerDeviceModel();

    private:
        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& _passiveBuzzerDeviceModel;

        uint32_t _frequency;
    
        bool _isPlaying;
    };
}
