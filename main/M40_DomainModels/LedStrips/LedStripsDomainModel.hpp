// @file LedStripsDomainModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../DomainModel.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M30_Messages/LedStrips/Color.hpp"
#include "../../M30_Messages/LedStrips/Position.hpp"
#include "../../M50_DeviceModels/Ws28xx/IWs28xxDeviceModel.hpp"
#include <cstdint>

namespace M50::Ws28xx
{
    class IWs28xxDeviceModel;
}

namespace M90::Algorithm
{
    class IAlgorithm;
}

namespace M40::LedStrips
{
    class LedStripsDomainModel : public DomainModel
    {
    public:
        static constexpr uint8_t NUMBER_OF_LED_STRIPS = 5;
 
        static constexpr uint8_t NUMBER_OF_LEDS_PER_LED_STRIP = 72;
        
        static constexpr uint16_t NUMBER_OF_LEDS = NUMBER_OF_LED_STRIPS * NUMBER_OF_LEDS_PER_LED_STRIP;

        explicit LedStripsDomainModel(
            M50::Ws28xx::IWs28xxDeviceModel& ws28xxDeviceModel,
            M50::IDeviceModel& deviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::Algorithm::IAlgorithm& algorithm);

        LedStripsDomainModel(
            const LedStripsDomainModel&) = delete;

        LedStripsDomainModel& operator=(
            const LedStripsDomainModel&) = delete;
    
        LedStripsDomainModel(
            LedStripsDomainModel&&) = delete;
    
        LedStripsDomainModel& operator=(
            LedStripsDomainModel&&) = delete;

        ~LedStripsDomainModel() override = default;

        M50::Ws28xx::IWs28xxDeviceModel& GetWs28xxDeviceModel();
    
        void SetBrightness(
            uint8_t brightness);
        
        void SetPixel(
            M30::LedStrips::Position position,
            M30::LedStrips::Color color);
        
        void SetFrameReady();

        [[nodiscard]] M30::Types::ELedStripsOrientation GetOrientation() const;

    private:
        void SwapXyIfVertical(
            M30::LedStrips::Position& position) const;

        uint16_t GetDeviceModelLedIndex(
            M30::LedStrips::Position& position) const;

        // NOLINTNEXTLINE cppcoreguidelines-avoid-c-arrays
        M30::LedStrips::Color 
            _leds[NUMBER_OF_LEDS_PER_LED_STRIP][NUMBER_OF_LED_STRIPS]; // NOSONAR: ESP32 preference
    
        M30::Types::ELedStripsOrientation _orientation;

        M50::Ws28xx::IWs28xxDeviceModel& _ws28xxDeviceModel;

        M90::Algorithm::IAlgorithm& _algorithm;
    };
}