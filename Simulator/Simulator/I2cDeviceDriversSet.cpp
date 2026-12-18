//#pragma once
//
//namespace M60::I2c
//{
//    I2cTask::I2cTask(
//        Context& context,
//        M60::I2c::Lcd2004DeviceDriver& lcd2004DeviceDriver,
//        M60::I2c::Mcp23017DeviceDriver& mcp23017DeviceDriver,
//        M60::SevenSegmentsDisplays::Tm1637DeviceDriver& tm1637DeviceDriverCentralPanel,
//        M60::SevenSegmentsDisplays::Tm1637DeviceDriver& tm1637DeviceDriverPlayer1,
//        M60::SevenSegmentsDisplays::Tm1637DeviceDriver& tm1637DeviceDriverPlayer2,
//        M90::Assert::IAssert& assert,
//        M90::String::IStringUtilities& stringUtilities)
//
//    class I2cDeviceDriver : public DeviceDriver
//    {
//    public:
//        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
//        explicit I2cDeviceDriver(
//            M90::Assert::IAssert& assert,
//            M90::String::IStringUtilities& stringUtilities);
//
//        I2cDeviceDriver(
//            const I2cDeviceDriver&) = delete;
//
//        I2cDeviceDriver& operator=(
//            const I2cDeviceDriver&) = delete;
//
//        I2cDeviceDriver(
//            I2cDeviceDriver&&) = delete;
//
//        I2cDeviceDriver& operator=(
//            I2cDeviceDriver&&) = delete;
//
//        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
//        ~I2cDeviceDriver() override;
//
//        M80::I2cService::II2cService& GetI2c();
//        void SetI2c(
//            M80::I2cService::II2cService& i2cService);
//
//        void SetConfiguration(
//            uint8_t port,
//            uint8_t sdaPin,
//            uint8_t sclPin,
//            uint32_t frequency);
//
//        void Initialize() override;
//
//        void Read(
//            uint8_t deviceAddress,
//            uint8_t* data,
//            size_t length);
//
//        void Write(
//            uint8_t deviceAddress,
//            const uint8_t* data,
//            size_t length);
//
//        uint8_t ReadRegister(
//            uint8_t deviceAddress,
//            uint8_t registerAddress);
//
//        void ReadRegister(
//            uint8_t deviceAddress,
//            uint8_t registerAddress,
//            uint8_t* data,
//            size_t length);
//
//        void WriteRegister(
//            uint8_t deviceAddress,
//            uint8_t registerAddress,
//            uint8_t data);
//
//        void WriteRegister(
//            uint8_t deviceAddress,
//            uint8_t registerAddress,
//            const uint8_t* data,
//            size_t length);
//
//    private:
//        void AssertValidPort(
//            uint8_t port);
//
//        uint8_t _port;
//
//        uint8_t _sdaPin;
//
//        uint8_t _sclPin;
//
//        uint32_t _frequency;
//
//        M80::I2cService::II2cService* _i2cService;
//    };
//}
