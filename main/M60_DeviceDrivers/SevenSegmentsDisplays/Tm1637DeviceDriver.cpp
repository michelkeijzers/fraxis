#include "Tm1637DeviceDriver.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../M80_Services/Gpio/Gpio.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"

namespace M60::SevenSegmentsDisplays
{
    Tm1637DeviceDriver::Tm1637DeviceDriver(
        uint8_t dataPin,
        uint8_t clockPin,
        M80::Gpio::IGpio& gpio,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities)
    :
        DeviceDriver(assert, stringUtilities),
        _dataPin(dataPin),
        _clockPin(clockPin),
        _gpio(gpio)
    {
        assert.IsEsp32Pin(Types::ETaskId::I2cTask, uint8_t(clockPin), "Clock pin");
        assert.IsEsp32Pin(Types::ETaskId::I2cTask, uint8_t(dataPin), "Data pin");
    }

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    Tm1637DeviceDriver::~Tm1637DeviceDriver() = default;

    void Tm1637DeviceDriver::Initialize()
    {
        using enum Types::ETaskId;
        GetAssert().Equals(
            I2cTask, GetGpio().ConfigAsOutput(_clockPin), ESP_OK, "Clock pin config");
        GetAssert().Equals(
            I2cTask, GetGpio().ConfigAsOutput(_dataPin), ESP_OK, "Data pin config");

        GetAssert().Equals(
            I2cTask, GetGpio().SetLevel(_clockPin, true), ESP_OK, "Clock pin set level");
        GetAssert().Equals(
            I2cTask, GetGpio().SetLevel(_dataPin, true), ESP_OK, "Data pin set level");

        MarkInitialized();
    }

    void Tm1637DeviceDriver::SetTm1637DeviceModel(
        M50::SevenSegmentsDisplays::ITm1637DeviceModel& tm1637DeviceModel)
    {
        _tm1637DeviceModel = &tm1637DeviceModel;
    }

    M50::SevenSegmentsDisplays::ITm1637DeviceModel& Tm1637DeviceDriver::GetTm1637DeviceModel()
    {
        return *_tm1637DeviceModel;
    }

    M80::Gpio::IGpio& Tm1637DeviceDriver::GetGpio()
    {
        return _gpio;
    }

    void Tm1637DeviceDriver::SendToDisplay()
    {
        auto& tm1637DeviceModel = 
            static_cast<M50::SevenSegmentsDisplays::ITm1637DeviceModel&>(GetTm1637DeviceModel());

        Start();
        WriteByte(0x40);
        Stop();

        for (uint8_t index = 0; index < tm1637DeviceModel.GetNumberOfDigits(); index++)
        {
            if (tm1637DeviceModel.IsCharacterDirty(index))
            {
                Start();
                WriteByte(0xC0 | index); // Address
                WriteByte(tm1637DeviceModel.GetCharacter(index));
                Stop();
            }
        }

        Start();
        if (tm1637DeviceModel.IsEnabled())
        {
            WriteByte(0x88 | tm1637DeviceModel.GetBrightness());
        }
        else
        {
            WriteByte(0x80); // Display off
        }
        Stop();

        tm1637DeviceModel.ClearDirty();
    }

    void Tm1637DeviceDriver::Start()
    {
        using enum Types::ETaskId;
        GetAssert().Equals(
            I2cTask,
            GetGpio().SetLevel(_dataPin, true),
            ESP_OK,
            "Clock pin set level high");
        GetAssert().Equals(
            I2cTask,
            GetGpio().SetLevel(_clockPin, true),
            ESP_OK,
            "Clock pin set level");
        GetGpio().DelayUs(3);

        GetAssert().Equals(
            I2cTask,
            GetGpio().SetLevel(_dataPin, false),
            ESP_OK,
            "Data pin set level low");
        GetGpio().DelayUs(3);
    }

    void Tm1637DeviceDriver::WriteByte(
        uint8_t data) // NOSONAR: ESP32 expect uint8_t
    {
        // Send 8 bits, LSB first
        for (int index = 0; index < 8; index++)
        {
            GetAssert().Equals(
                Types::ETaskId::I2cTask,
                GetGpio().SetLevel(_clockPin, false),
                ESP_OK,
                "Clock pin set level low");
            GetGpio().DelayUs(3);

            GetAssert().Equals(
                Types::ETaskId::I2cTask, GetGpio().SetLevel(
                    _dataPin, (data >> index) & 0x01),  // NOSONAR: ESP32 expects uint8_t
                ESP_OK,
                "Data pin set level");
            GetGpio().DelayUs(3);

            GetAssert().Equals(
                Types::ETaskId::I2cTask,
                GetGpio().SetLevel(_clockPin, true),
                ESP_OK,
                "Clock pin set level high");
            GetGpio().DelayUs(3);
        }
    }

    void Tm1637DeviceDriver::Stop()
    {
        using enum Types::ETaskId;

        GetAssert().Equals(
            I2cTask,
            GetGpio().SetLevel(_clockPin, false),
            ESP_OK,
            "Clock pin set level low");
        GetGpio().DelayUs(3);

        GetAssert().Equals(
            I2cTask,
            GetGpio().SetLevel(_dataPin, false),
            ESP_OK,
            "Data pin set level low");
        GetGpio().DelayUs(3);

        GetAssert().Equals(
            I2cTask,
            GetGpio().SetLevel(_clockPin, true),
            ESP_OK,
            "Clock pin set level high");
        GetGpio().DelayUs(3);

        GetAssert().Equals(
            I2cTask,
            GetGpio().SetLevel(_dataPin, true),
            ESP_OK,
            "Data pin set level high");
        GetGpio().DelayUs(3);
    }
}
