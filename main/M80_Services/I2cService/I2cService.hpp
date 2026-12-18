// @file I2cService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "II2cService.hpp"
#include "../Service.hpp"

namespace M90::Assert
{
    class IAssert;
}

namespace M80::I2cService
{
    class I2cService : public Service, public II2cService
    {
    public:
        explicit I2cService(
            M90::Assert::IAssert& assert);

        I2cService(
            const I2cService&) = delete;

        I2cService& operator=(
            const I2cService&) = delete;

        I2cService(
            I2cService&&) = delete;

        I2cService& operator=(
            I2cService&&) = delete;

        virtual ~I2cService() = default;
    };
}
