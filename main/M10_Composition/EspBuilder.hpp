// @file EspBuilder.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#pragma once

#include "Builder.hpp"

namespace M10
{
    class EspBuilder : public Builder
    {
    public:
        EspBuilder() = default;

        EspBuilder(const EspBuilder& ) = delete;

        EspBuilder& operator=(const EspBuilder& ) = delete;

        EspBuilder(EspBuilder &&) = delete;

        EspBuilder& operator=(EspBuilder &&) = delete;

        ~EspBuilder() override = default;

      protected:
        void BuildServicesContext() override;
    };
} // namespace M10

#endif // ESP_PLATFORM
