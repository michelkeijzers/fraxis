// @file RmtService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../Service.hpp"
#include "IRmtService.hpp" 

namespace M90::Assert
{
    class IAssert;
}

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4250)
#endif

namespace M80::RmtService
{
    class RmtService : public Service, public IRmtService
    {
    public:
        explicit RmtService(
            M90::Assert::IAssert& assert);

        RmtService(
            const RmtService&) = delete;

        RmtService& operator=(
            const RmtService&) = delete;

        RmtService(
            RmtService&&) = delete;

        RmtService& operator=(
            RmtService&&) = delete;

        virtual ~RmtService() = default;
    };
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif
