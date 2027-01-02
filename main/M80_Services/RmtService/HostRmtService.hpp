// @file HostRmtService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "RmtService.hpp"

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
    class HostRmtService : public RmtService
    {
    public:
        explicit HostRmtService(
            M90::Assert::IAssert& assert);

        ~HostRmtService() = default;

    private:
        esp_err_t DelEncoder(uint8_t channel) override;
        
        esp_err_t DelChannel(uint8_t channel) override;

        esp_err_t NewTxChannel(
            uint8_t channel,
            uint8_t pin) override;
        
        esp_err_t Enable(uint8_t channel) override;

        esp_err_t NewBytesEncoder(uint8_t channel,
                                  const BytesEncoderConfig &config) override;

        esp_err_t Transmit(
            uint8_t channel,
            const void* payload,
            size_t payload_bytes) override;
        
        esp_err_t TxWaitAllDone(
            uint8_t channel,
            uint32_t timeoutInMs) override;
    };
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif
