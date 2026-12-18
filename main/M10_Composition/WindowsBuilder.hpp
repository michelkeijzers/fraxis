// @file WindowsBuilder.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Builder.hpp"

namespace M10
{
    class WindowsBuilder : public Builder
    {
    public:
        explicit WindowsBuilder() = default;

        ~WindowsBuilder() = default;

      protected:
        void BuildServicesContext() override;
    };
} // namespace M10
