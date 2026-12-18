// @file SpiService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../Service.hpp"
#include "ISpiService.hpp"

namespace M90::Assert
{
    class IAssert;
}

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4250)
#endif

namespace M80::SpiService
{
    class SpiService : public Service, public ISpiService
    {
    public:
        explicit SpiService(
            M90::Assert::IAssert& assert);

        SpiService(
            const SpiService&) = delete;

        SpiService& operator=(
            const SpiService&) = delete;

        SpiService(
            SpiService&&) = delete;

        SpiService& operator=(
            SpiService&&) = delete;

        virtual ~SpiService() = default;
    };
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif
