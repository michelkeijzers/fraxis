// @file SdCardI2s.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SdCardI2s.hpp"
#include "../../../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"

namespace M40::I2s
{
    SdCardAudio::SdCardAudio()
    : 
        _microSdCard(nullptr)
    {
        // No functionality required
    }

    void SdCardAudio::SetMicroSdCard(
        MicroSdCardDomainModel& microSdCard)
    {
        _microSdCard = &microSdCard;
    }

    bool SdCardAudio::LoadSample( // NOSONAR S5817: const
        uint8_t sampleId,
        const std::string& /* filename */)
    {
        // NOSONAR TODO SD
        if (sampleId >= MAX_SAMPLES)
        {
            return true;
        }

        return false;
    }

    bool SdCardAudio::SaveSample( // NOSONAR S5817: const
        uint8_t sampleId,
        const std::string& /* filename */,
        const int16_t* /* data */,
        size_t /* length */)
    {
        // NOSONAR TODO SD
        if (sampleId >= MAX_SAMPLES)
        {
            return true;
        }

        return false;
    }

    const int16_t* SdCardAudio::GetSample(
        uint8_t sampleId) const
    {
        // NOSONAR TODO SD
        if (sampleId >= MAX_SAMPLES)
        {
            return nullptr;
        }
        return _samples[sampleId].data();
    }

    size_t SdCardAudio::GetSampleLength(
        uint8_t sampleId) const
    {
        // NOSONAR TODO SD
        if (sampleId >= MAX_SAMPLES)
        {
            return 0;
        }
        return _samples[sampleId].size();
    }

    bool SdCardAudio::PlaySample( // NOSONAR S5817: const
        uint8_t /* sampleId */)
    {
        // NOSONAR TODO SD
        return false;
    }

    bool SdCardAudio::StreamMusic( //  NOSONAR const TODO
        const std::string& /* filename */)
    {
        // NOSONAR TODO SD
        return false;
    }
}
