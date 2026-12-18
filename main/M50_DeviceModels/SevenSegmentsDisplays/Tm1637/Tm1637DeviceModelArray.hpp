// @file Tm1637DeviceModelArray.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../../M30_Messages/Types.hpp"
#include <array>
#include <memory>

namespace M50::SevenSegmentsDisplays
{
    class Tm1637DeviceModel;

    using Tm1637DeviceModelArray = std::array<
        std::unique_ptr<M50::SevenSegmentsDisplays::Tm1637DeviceModel>,
        static_cast<uint8_t>(M30::Types::ETm1637Id::Last)>;
}
