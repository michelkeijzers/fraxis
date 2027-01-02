// @file ServicesContextTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M10_Composition/ServicesContext.hpp"
#include "M80_Services/GpioService/IGpioService.hpp"
#include "M80_Services/I2cService/II2cService.hpp"
#include "M80_Services/NvsService/INvsService.hpp"
#include "M80_Services/PwmService/IPwmService.hpp"
#include "M80_Services/RandomService/IRandomService.hpp"
#include "M80_Services/RmtService/IRmtService.hpp"
#include "M80_Services/SpiService/ISpiService.hpp"
#include "M80_Services/UartService/IUartService.hpp"
#include "M81_RtosServices/RtosQueue/RtosQueue.hpp"
#include "M81_RtosServices/RtosService/IRtosService.hpp"
#include "M81_RtosServices/RtosTask/IRtosTask.hpp"
#include <memory>
#include <utility>

namespace
{
    class FakeRtosService final : public M81::RtosService::IRtosService
    {
    public:
        std::unique_ptr<M81::RtosTask::IRtosTask> CreateTask(
            TaskFunction_t,
            const char*,
            uint32_t,
            uint8_t,
            uint8_t,
            void*) override
        {
            return nullptr;
        }

        std::unique_ptr<M81::RtosQueue::RtosQueue> CreateQueue(
            uint32_t,
            uint32_t) override
        {
            return nullptr;
        }

        uint32_t GetFreeHeapBytes() override { return 0; }

        uint32_t GetMinimumFreeHeapBytes() override { return 0; }

        uint32_t GetLargestFreeBlockBytes() override { return 0; }

        PlatformInfo GetPlatformInfo() override
        {
            return { "Test", "Unknown", "test", 0u,
                "Jan 1 2026", "12:00:00", "unknown", "none" };
        }
    };

    class FakeGpioService final : public M80::GpioService::IGpioService
    {
    public:
        esp_err_t ConfigAsOutput(uint8_t) override { return ESP_OK; }

        esp_err_t ConfigAsInterruptInput(uint8_t) override { return ESP_OK; }

        esp_err_t SetLevel(uint8_t, bool) override { return ESP_OK; }

        esp_err_t InstallIsrService() override { return ESP_OK; }

        esp_err_t AddMcp23017InterruptHandler(
            int,
            void (*)(void*),
            void*) override
        {
            return ESP_OK;
        }

        void DelayUs(uint32_t) override
        {
        }
    };

    class FakeI2cService final : public M80::I2cService::II2cService
    {
    public:
        bool IsValidPort(uint8_t) override { return true; }

        esp_err_t ParamConfig(uint8_t, uint8_t, uint8_t, uint32_t) override
        {
            return ESP_OK;
        }

        esp_err_t DriverInstall(uint8_t) override { return ESP_OK; }

        esp_err_t MasterWriteToDevice(
            uint8_t,
            uint8_t,
            const uint8_t*,
            size_t,
            uint32_t) override
        {
            return ESP_OK;
        }

        esp_err_t MasterReadFromDevice(
            uint8_t,
            uint8_t,
            uint8_t*,
            size_t,
            uint32_t) override
        {
            return ESP_OK;
        }

        void* CmdLinkCreate() override { return nullptr; }

        void CmdLinkDelete(void*) override
        {
        }

        esp_err_t MasterStart(void*) override { return ESP_OK; }

        esp_err_t MasterWriteDeviceAddress(void*, uint8_t) override
        {
            return ESP_OK;
        }

        esp_err_t MasterWriteRegisterAddress(void*, uint8_t) override
        {
            return ESP_OK;
        }

        esp_err_t MasterWriteByte(void*, uint8_t) override { return ESP_OK; }

        esp_err_t MasterReadByte(void*, uint8_t*) override { return ESP_OK; }

        esp_err_t MasterWrite(void*, const uint8_t*, size_t) override
        {
            return ESP_OK;
        }

        esp_err_t MasterRead(void*, uint8_t*, size_t) override
        {
            return ESP_OK;
        }

        esp_err_t MasterStop(void*) override { return ESP_OK; }

        esp_err_t MasterCmdBegin(uint8_t, void*, uint32_t) override
        {
            return ESP_OK;
        }
    };

    class FakeSpiService final : public M80::SpiService::ISpiService
    {
    public:
        bool IsValidPort(uint8_t) override { return true; }

        bool ParamConfig(
            uint8_t,
            uint8_t,
            uint8_t,
            uint8_t,
            uint8_t,
            uint32_t) override
        {
            return true;
        }

        bool DriverInstall(uint8_t) override { return true; }

        bool Transfer(
            uint8_t,
            const uint8_t*,
            uint8_t*,
            size_t,
            uint32_t) override
        {
            return true;
        }

        bool Write(uint8_t, const uint8_t*, size_t, uint32_t) override
        {
            return true;
        }

        bool Read(uint8_t, uint8_t*, size_t, uint32_t) override
        {
            return true;
        }

        void* TransactionCreate(uint8_t, size_t) override { return nullptr; }

        void TransactionDelete(void*) override
        {
        }

        bool TransactionAddCommand(void*, uint16_t, size_t) override
        {
            return true;
        }

        bool TransactionAddData(
            void*,
            const uint8_t*,
            size_t,
            bool) override
        {
            return true;
        }

        bool TransactionExecute(void*, uint32_t) override { return true; }
    };

    class FakeRmtService final : public M80::RmtService::IRmtService
    {
    public:
        esp_err_t DelEncoder(uint8_t) override { return ESP_OK; }

        esp_err_t DelChannel(uint8_t) override { return ESP_OK; }

        esp_err_t NewTxChannel(uint8_t, uint8_t) override { return ESP_OK; }

        esp_err_t Enable(uint8_t) override { return ESP_OK; }

        esp_err_t NewBytesEncoder(
            uint8_t /* channel */,
            const M80::RmtService::BytesEncoderConfig & /* config */) override
        {
            return ESP_OK;
        }

        esp_err_t Transmit(uint8_t, const void*, size_t) override
        {
            return ESP_OK;
        }

        esp_err_t TxWaitAllDone(uint8_t, uint32_t) override { return ESP_OK; }
    };

    class FakeRandomService final : public M80::RandomService::IRandomService
    {
    public:
        uint32_t GetRandom() override { return 0; }

        uint8_t GetNext8() override { return 0; }

        uint16_t GetNext16() override { return 0; }

        uint32_t GetNext() override { return 0; }

        uint32_t GetNext(uint32_t) override { return 0; }

        uint32_t GetNextBetween(uint32_t, uint32_t) override { return 0; }
    };

    class FakeUartService final : public M80::UartService::IUartService
    {
    public:
        void Initialize(
            uint8_t, uint8_t, uint8_t, uint32_t, uint16_t, uint16_t) override
        {
        }

        void Send(uint8_t, std::span<const std::byte>) override
        {
        }

        std::size_t Receive(uint8_t, std::span<std::byte>) override
        {
            return 0u;
        }
    };

    class FakeNvsService final : public M80::NvsService::INvsService
    {
    public:
        esp_err_t Initialize() override { return ESP_OK; }

        void SetPartition(std::string_view) override
        {
        }

        void SetNamespace(std::string_view) override
        {
        }

        esp_err_t ReadString(std::string_view, std::string&) override
        {
            return ESP_OK;
        }

        esp_err_t WriteString(std::string_view, std::string_view) override
        {
            return ESP_OK;
        }

        esp_err_t ReadUint8(std::string_view, uint8_t&) override
        {
            return ESP_OK;
        }

        esp_err_t WriteUint8(std::string_view, uint8_t) override
        {
            return ESP_OK;
        }

        esp_err_t ReadUint16(std::string_view, uint16_t&) override
        {
            return ESP_OK;
        }

        esp_err_t WriteUint16(std::string_view, uint16_t) override
        {
            return ESP_OK;
        }

        esp_err_t ReadUint32(std::string_view, uint32_t&) override
        {
            return ESP_OK;
        }

        esp_err_t WriteUint32(std::string_view, uint32_t) override
        {
            return ESP_OK;
        }

        esp_err_t ReadBlob(std::string_view, uint8_t*, size_t&) override
        {
            return ESP_OK;
        }

        esp_err_t WriteBlob(
            std::string_view,
            const uint8_t*,
            size_t) override
        {
            return ESP_OK;
        }

        esp_err_t EraseKey(std::string_view) override { return ESP_OK; }

        esp_err_t EraseNamespace() override { return ESP_OK; }

        esp_err_t Close() override { return ESP_OK; }

        bool GetStats(M80::NvsService::NvsStats &stats) override
        {
            (void)stats;
            return false;
        }

        esp_err_t CommitAndClose() override { return ESP_OK; }
    };

    class FakePwmService final : public M80::PwmService::IPwmService
    {
    public:
        void Config(uint8_t, uint32_t, float) override
        {
        }

        esp_err_t ConfigTimer() override { return ESP_OK; }

        uint8_t GetPin() const override { return 0; }

        uint32_t GetFrequency() const override { return 0; }

        esp_err_t SetFrequency(uint32_t) override { return ESP_OK; }

        esp_err_t AdjustFrequency() override { return ESP_OK; }

        float GetDutyCycle() const override { return 0.0F; }

        esp_err_t SetDutyCycle(float) override { return ESP_OK; }

        esp_err_t AdjustDutyCycle() override { return ESP_OK; }

        bool GetStarted() const override { return false; }

        esp_err_t Start() override { return ESP_OK; }

        esp_err_t Stop() override { return ESP_OK; }

        esp_err_t LedcStop() override { return ESP_OK; }
    };

    TEST(M10ServicesContext, SettersStoreInstances)
    {
        M10::ServicesContext context;

        auto rtos = std::make_unique<FakeRtosService>();
        auto gpio = std::make_unique<FakeGpioService>();
        auto i2c = std::make_unique<FakeI2cService>();
        auto spi = std::make_unique<FakeSpiService>();
        auto rmt = std::make_unique<FakeRmtService>();
        auto random = std::make_unique<FakeRandomService>();
        auto uart = std::make_unique<FakeUartService>();
        auto nvs = std::make_unique<FakeNvsService>();
        auto pwm = std::make_unique<FakePwmService>();

        M81::RtosService::IRtosService* rtosPtr = rtos.get();
        M80::GpioService::IGpioService* gpioPtr = gpio.get();
        M80::I2cService::II2cService* i2cPtr = i2c.get();
        M80::SpiService::ISpiService* spiPtr = spi.get();
        M80::RmtService::IRmtService* rmtPtr = rmt.get();
        M80::RandomService::IRandomService* randomPtr = random.get();
        M80::UartService::IUartService* uartPtr = uart.get();
        M80::NvsService::INvsService* nvsPtr = nvs.get();
        M80::PwmService::IPwmService* pwmPtr = pwm.get();

        context.SetRtos(std::move(rtos));
        context.SetGpio(std::move(gpio));
        context.SetI2c(std::move(i2c));
        context.SetSpi(std::move(spi));
        context.SetRmt(std::move(rmt));
        context.SetRandom(std::move(random));
        context.SetUart(std::move(uart));
        context.SetNvs(std::move(nvs));
        context.SetPwm(std::move(pwm));

        CHECK(&context.GetRtos() == rtosPtr);
        CHECK(&context.GetGpio() == gpioPtr);
        CHECK(&context.GetI2c() == i2cPtr);
        CHECK(&context.GetSpi() == spiPtr);
        CHECK(&context.GetRmt() == rmtPtr);
        CHECK(&context.GetRandom() == randomPtr);
        CHECK(&context.GetUart() == uartPtr);
        CHECK(&context.GetNvs() == nvsPtr);
        CHECK(&context.GetPwm() == pwmPtr);
    }

    TEST(M10ServicesContext, SettersReplaceExistingInstances)
    {
        M10::ServicesContext context;

        auto first = std::make_unique<FakeGpioService>();
        auto second = std::make_unique<FakeGpioService>();
        M80::GpioService::IGpioService* secondPtr = second.get();

        context.SetGpio(std::move(first));
        context.SetGpio(std::move(second));

        CHECK(&context.GetGpio() == secondPtr);
    }
}
