// @file Ws28xxDeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Ws28xxDeviceDriver.hpp"
#include "../../M00_System/BuildFlags.hpp"
#include "../../M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.hpp"
#include "IWs2812Rmt.hpp"

namespace M60::Ws28xx
{
Ws28xxDeviceDriver::Ws28xxDeviceDriver(
    M50::IDeviceModel &deviceModel,
    M50::Ws28xx::IWs28xxDeviceModel &ws28xxDeviceModel, uint16_t numberOfLeds,
    IWs2812Rmt &ws2812Rmt, M90::Assert::IAssert &assert,
    M90::String::IStringUtilities &stringUtilities)
    : DeviceDriver(deviceModel, assert, stringUtilities),
      _ws28xxDeviceModel(ws28xxDeviceModel), _ws2812Rmt(ws2812Rmt),
      _grbBuffer(numberOfLeds), _framePending(false)
{
    // No actions required.
}

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    Ws28xxDeviceDriver::~Ws28xxDeviceDriver() = default;

    void Ws28xxDeviceDriver::Initialize()
    {
#if FRAXIS_DISABLE_LED_STRIPS
        return;
#endif
        _framePending = false;
        if (!_ws2812Rmt.Initialize())
        {
            return;
        }
        MarkInitialized();
    }

    bool Ws28xxDeviceDriver::WriteToLedStrip()
    {
#if FRAXIS_DISABLE_LED_STRIPS
        return false;
#endif
        if (!IsInitialized())
        {
            return false;
        }

        if (!_framePending)
        {
            if (!_ws28xxDeviceModel.FillGrbBufferToSend(_grbBuffer))
            {
                return false;
            }
            _framePending = true;
        }

        if (!_ws2812Rmt.Transmit(
                reinterpret_cast<const uint8_t *>( // NOSONAR ESP32 prefers
                                                   // char*
                    _grbBuffer.data())))
        {
            return false;
        }

        _framePending = false;
        return true;
    }

    void Ws28xxDeviceDriver::WaitForLedStrip()
    {
#if FRAXIS_DISABLE_LED_STRIPS
        return;
#endif
        _ws2812Rmt.WaitUntilDone();
    }
}
