#pragma once

#include "../../M30_Messages/Types.hpp"
#include <array>
#include <memory>

namespace M40::SevenSegmentsDisplays
{
    class Tm1637DomainModel;

    using Tm1637DomainModelArray = std::array<
        std::unique_ptr<M40::SevenSegmentsDisplays::Tm1637DomainModel>, 
        static_cast<uint8_t>(M30::Types::ETm1637Id::Last)>;
}
