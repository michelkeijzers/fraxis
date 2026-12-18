// @file EspRandomService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#pragma once

#include "RandomService.hpp"

namespace M90::Assert
{
    class IAssert;
}

namespace M80::RandomService
{
    class EspRandomService : public RandomService
    {
    public:
        explicit EspRandomService(
            M90::Assert::IAssert& assert);

        EspRandomService(
            const EspRandomService&) = delete;

        EspRandomService& operator=(
            const EspRandomService&) = delete;

        EspRandomService(
            EspRandomService&&) = delete;

        EspRandomService& operator=(
            EspRandomService&&) = delete;

        ~EspRandomService() override;

    private:
        uint32_t GetRandom() override;
    };
}

#endif // ESP_PLATFORM
