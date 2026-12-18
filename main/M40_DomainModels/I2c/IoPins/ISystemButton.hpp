// @file ISystemButton.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../../M90_Utilities/Dirty/Dirty.hpp"

namespace M40::I2c
{
    class ISystemButton
    {
    public:
        virtual ~ISystemButton() = default;

        virtual void UpdateInput() = 0;
        
        virtual bool GetState() const = 0;

        virtual M90::Dirty::Dirty& GetStateDirty() = 0;
    };
}
