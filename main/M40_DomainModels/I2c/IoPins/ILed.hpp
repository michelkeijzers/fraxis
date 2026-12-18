// @file ILed.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../../M30_Messages/Types.hpp"

namespace M40::I2c
{
    class ILed
    {
    public:
        virtual ~ILed() = default;

        virtual void SetState(
            bool state) = 0;

        [[nodiscard]] virtual bool GetState() const = 0;
    };
}
