// @file PassiveBuzzerDeviceModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerDeviceModel.hpp"

namespace M50::PassiveBuzzer
{
    PassiveBuzzerDeviceModel::PassiveBuzzerDeviceModel(
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :
        DeviceModel(assert, log, stringUtilities),
        _frequency(0),
        _isPlaying(false)
    {}

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    PassiveBuzzerDeviceModel::~PassiveBuzzerDeviceModel() = default;

    void PassiveBuzzerDeviceModel::Initialize()
    {
        // No functionality required.
        MarkInitialized();
    }

    uint32_t PassiveBuzzerDeviceModel::GetFrequency() const
    {
        return _frequency;
    }

    void PassiveBuzzerDeviceModel::SetFrequency(
        uint32_t frequency)
    {
        _frequency = frequency;
    }

    bool PassiveBuzzerDeviceModel::IsPlaying() const
    {
        return _isPlaying;
    }

    void PassiveBuzzerDeviceModel::SetPlaying(
        bool playing)
    {
        _isPlaying = playing;
    }
}
