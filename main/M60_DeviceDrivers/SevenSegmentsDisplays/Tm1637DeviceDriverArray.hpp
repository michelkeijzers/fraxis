// @file Tm1637DeviceDriverArray.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/Types.hpp"
#include <array>
#include <memory>

namespace M60::SevenSegmentsDisplays
{
    class Tm1637DeviceDriver;

    using Tm1637DeviceDriverArray = std::array<
        std::unique_ptr<M60::SevenSegmentsDisplays::Tm1637DeviceDriver>,
        static_cast<uint8_t>(M30::Types::ETm1637Id::Last)>;
}
