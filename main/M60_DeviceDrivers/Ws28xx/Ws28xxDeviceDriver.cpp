// @file Ws28xxDeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Ws28xxDeviceDriver.hpp"
#include "Ws2812Rmt.hpp"
#include "../../M50_DeviceModels/Ws28xx/IWs28xxDeviceModel.hpp"
#include "../../M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.hpp"
#include <algorithm>
#include <vector>

namespace M60::Ws28xx
{
    Ws28xxDeviceDriver::Ws28xxDeviceDriver(
        M50::IDeviceModel& deviceModel,
        M50::Ws28xx::IWs28xxDeviceModel& ws28xxDeviceModel,
        uint16_t numberOfLeds,
        IWs2812Rmt& ws2812Rmt,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities)
    :
        DeviceDriver(deviceModel, assert, stringUtilities),
        _ws28xxDeviceModel(ws28xxDeviceModel),
        _numberOfLedsPerChannel{ numberOfLeds, 0, 0 },
        _ws2812Rmts{ &ws2812Rmt, nullptr, nullptr },
        _channelBuffers{},
        _numberOfRmtChannels(1)
    {
        _channelBuffers[0].resize(numberOfLeds);
    }

    Ws28xxDeviceDriver::Ws28xxDeviceDriver(
        M50::IDeviceModel& deviceModel,
        M50::Ws28xx::IWs28xxDeviceModel& ws28xxDeviceModel,
        const std::array<uint16_t, NUMBER_OF_LED_STRIP_CHANNELS>&
            numberOfLedsPerChannel,
        const std::array<IWs2812Rmt*, NUMBER_OF_LED_STRIP_CHANNELS>&
            ws2812rmts,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities)
    :
        DeviceDriver(deviceModel, assert, stringUtilities),
        _ws28xxDeviceModel(ws28xxDeviceModel),
        _numberOfLedsPerChannel(numberOfLedsPerChannel),
        _ws2812Rmts(ws2812rmts),
        _channelBuffers{},
        _numberOfRmtChannels(NUMBER_OF_LED_STRIP_CHANNELS)
    {
        for (uint8_t channel = 0; channel < _numberOfRmtChannels; ++channel)
        {
            _channelBuffers[channel].resize(_numberOfLedsPerChannel[channel]);
        }
    }

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    Ws28xxDeviceDriver::~Ws28xxDeviceDriver() = default;

    void Ws28xxDeviceDriver::Initialize()
    {
        for (uint8_t channel = 0; channel < _numberOfRmtChannels; ++channel)
        {
            if (_ws2812Rmts[channel] != nullptr)
            {
                _ws2812Rmts[channel]->Initialize();
            }
        }
        MarkInitialized();
    }

    void Ws28xxDeviceDriver::WriteToLedStrip()
    {
        // Channel 0 is the 5x72 LED strip on GPIO38.
        if (_ws2812Rmts[0] != nullptr)
        {
            _ws28xxDeviceModel.FillGrbBufferToSend(_channelBuffers[0]);
            _ws2812Rmts[0]->Send(reinterpret_cast<const unsigned char*>( // NOSONAR ESP32 prefers char*
                _channelBuffers[0].data()));
        }

        // Channels 1 and 2 are the player 1 and player 2 16x16 matrices.
        // Each matrix has its own buffer. Matrix effects are not modeled yet,
        // so the matrices stay black.
        for (uint8_t channel = 1; channel < _numberOfRmtChannels; ++channel)
        {
            if (_ws2812Rmts[channel] != nullptr)
            {
                std::fill(
                    _channelBuffers[channel].begin(),
                    _channelBuffers[channel].end(),
                    M50::Ws28xx::IWs28xxDeviceModel::RgbStruct{ 0, 0, 0 });
                _ws2812Rmts[channel]->Send(reinterpret_cast<const unsigned char*>( // NOSONAR ESP32 prefers char*
                    _channelBuffers[channel].data()));
            }
        }
    }
}
