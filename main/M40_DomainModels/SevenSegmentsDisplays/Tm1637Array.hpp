#pragma once

#include "../../M30_Messages/Types.hpp"
#include <array>
#include <memory>

namespace M40::SevenSegmentsDisplays
{
    class Tm1637;

    using Tm1637Array = std::array<
        std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637>, 
        static_cast<uint8_t>(Types::ETm1637Id::Last)>;
}
