// @file IDeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M90_Utilities/Dirty/Dirty.hpp"
#include "../M90_Utilities/Initializable/Initializable.hpp"

namespace M90
{
    namespace Assert
    {
        class IAssert;
    }

    namespace String
    {
        class IStringUtilities;
    }
}

namespace M50
{
    class IDeviceModel : public M90::Dirty::Dirty, public M90::Initializable::Initializable
    {
    public:
        ~IDeviceModel() override = default;

        //TODO virtual M90::Assert::IAssert& GetAssert() const = 0;

        //virtual M90::String::IStringUtilities& GetStringUtilities() const = 0;
    };
}
