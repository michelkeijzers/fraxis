// @file RtosService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M80_Services/Service.hpp"
#include "IRtosService.hpp"
#include <cstdint>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4250)
#endif

namespace M81
{
    namespace RtosQueue
    {
        class IRtosQueue;
    }

    namespace RtosTask
    {
        class IRtosTask;
    }
}

namespace M90::Assert
{
    class IAssert;
}

namespace M81::RtosService
{
    class RtosService : public M80::Service, public IRtosService
    {
    public:
        using TaskFunction_t = void (*)(void*);

        explicit RtosService(
            M90::Assert::IAssert& assert);

        RtosService(
            const RtosService&) = delete;

        RtosService& operator=(
            const RtosService&) = delete;

        RtosService(
            RtosService&&) = delete;
        
        RtosService& operator=(
            RtosService&&) = delete;

        virtual ~RtosService() = default;
    };
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif
