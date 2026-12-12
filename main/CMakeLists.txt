set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(COMPONENT_SRCS
    "M00_System/DeviceSettingsValidator.cpp"
    "M00_System/DiagnosticsManager.cpp"
    "M00_System/Tasks/DiagnosticsTask.cpp"
    "M00_System/Tasks/I2cTask.cpp"
    "M00_System/Tasks/LedStripsTask.cpp"
    "M00_System/Tasks/PassiveBuzzerTask.cpp"
    "M00_System/Tasks/SevenSegmentsDisplaysTask.cpp"
    "M00_System/Tasks/SpiTask.cpp"
    "M00_System/WatchDog.cpp"
    "M00_System/Queues/DiagnosticsQueueReader.cpp"
    "M00_System/Queues/DiagnosticsQueueWriter.cpp"
    "M00_System/main.cpp"
    "M00_System/Orchestrator.cpp"

    "M10_Composition/Builder/Builder.cpp"
    "M10_Composition/Builder/EspBuilder.cpp"
    "M10_Composition/Builder/TasksBuilder.cpp"
    "M10_Composition/Builder/ApplicationsTask/ApplicationsTaskBuilder.cpp"
    "M10_Composition/Builder/DiagnosticsTask/DiagnosticsTaskBuilder.cpp"
    "M10_Composition/Builder/LedStripsTask/LedStripsTaskBuilder.cpp"
    "M10_Composition/Builder/PassiveBuzzerTask/PassiveBuzzerTaskBuilder.cpp"
    "M10_Composition/Builder/SevenSegmentsDisplaysTask/SevenSegmentsDisplaysTaskBuilder.cpp"
    "M10_Composition/Builder/SpiTask/SpiTaskBuilder.cpp"
    "M10_Composition/Context/Context.cpp"
    "M10_Composition/Context/DomainModelsContext.cpp"
    "M10_Composition/Context/DomainModelsQueueProcessorsContext.cpp"
    "M10_Composition/Context/DeviceModelsContext.cpp"
    "M10_Composition/Context/DeviceDriversContext.cpp"
    "M10_Composition/Context/TaskDeviceDriversDelegatesContext.cpp"
    "M10_Composition/Context/ServicesContext.cpp"
    "M10_Composition/Context/TasksContext.cpp"
    "M10_Composition/Context/QueuesContext.cpp"
    "M10_Composition/Context/UtilitiesContext.cpp"
    "M10_Composition/Context/Applications/ApplicationsContext.cpp"
    "M10_Composition/Context/Diagnostics/DiagnosticsContext.cpp"
    "M10_Composition/Context/LedStrips/LedStripsContext.cpp"
    "M10_Composition/Context/PassiveBuzzer/PassiveBuzzerContext.cpp"
    "M10_Composition/Context/SevenSegmentsDisplays/SevenSegmentsDisplaysContext.cpp"
    "M10_Composition/Context/Spi/SpiContext.cpp"
    
    "M20_Applications/ApplicationsTask.cpp"
    "M20_Applications/ApplicationsManager.cpp"
    "M20_Applications/ApplicationsFactory.cpp"
    "M20_Applications/ApplicationArena.cpp"
    "M20_Applications/Applications/IApplication.cpp"
    "M20_Applications/Applications/Application.cpp"
    "M20_Applications/Applications/ApplicationsInfo.cpp"
    "M20_Applications/Applications/Send.cpp"
    "M20_Applications/Games/Game.cpp"
    "M20_Applications/Games/Highscore.cpp"
    "M20_Applications/Games/Highscores.cpp"
    "M20_Applications/Queues/I2cInputQueueReader.cpp"
    "M20_Applications/Queues/I2cOutputQueueWriter.cpp"
    "M20_Applications/Queues/LedStripsQueueWriter.cpp"
    "M20_Applications/Queues/PassiveBuzzerQueueWriter.cpp"
    "M20_Applications/Queues/SevenSegmentsDisplaysQueueWriter.cpp"
    "M20_Applications/Queues/SpiInputQueueReader.cpp"
    "M20_Applications/Queues/SpiOutputQueueWriter.cpp"
    "M20_Applications/Queues/QueueWriters.cpp"
    "M20_Applications/IoStates/IoStates.cpp"
    "M20_Applications/IoStates/JoystickState.cpp"
    "M20_Applications/IoStates/ButtonState.cpp"
    "M20_Applications/IEventListener.cpp"
    "M20_Applications/Nvs/NvsApplicationsInfo.cpp"
    "M20_Applications/Nvs/NvsSettings.cpp"
    "M20_Applications/Utilities/Utility.cpp"

    "M21_Games/Pong.cpp"
    
    "M24_Utilities/AutoRun.cpp"

    "M27_Menu/MenuApplication.cpp"
    "M27_Menu/States/States.cpp"
    "M27_Menu/States/ApplicationModesStates.cpp"
    "M27_Menu/States/ApplicationSelectionStates.cpp"
    "M27_Menu/States/HighscoresStates.cpp"
    "M27_Menu/States/SettingsStates.cpp"
    "M27_Menu/Renderer/Renderer.cpp"
    "M27_Menu/Renderer/StatesRenderer.cpp"

    "M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.cpp"
    "M30_Messages/Diagnostics/DiagnosticsQueue.cpp"
    "M30_Messages/I2c/I2cInputQueue.cpp"
    "M30_Messages/I2c/I2cOutputQueue.cpp"
    "M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.cpp"
    "M30_Messages/LedStrips/LedStripsQueue.cpp"
    "M30_Messages/LedStrips/Color.cpp"
    "M30_Messages/LedStrips/Position.cpp"
    "M30_Messages/Spi/SpiInputQueue.cpp"
    "M30_Messages/Spi/SpiOutputQueue.cpp"
    "M30_Messages/Queue.cpp"
    "M30_Messages/QueueProcessor.cpp"

    "M40_DomainModels/DomainModel.cpp"
    "M40_DomainModels/SevenSegmentsDisplays/Tm1637.cpp"
    "M40_DomainModels/I2c/Lcd2004/Lcd2004.cpp"
    "M40_DomainModels/I2c/IoPins/IoPins.cpp"
    "M40_DomainModels/I2c/IoPins/Joystick.cpp"
    "M40_DomainModels/I2c/IoPins/Led.cpp"
    "M40_DomainModels/I2c/IoPins/SystemButton.cpp"
    "M40_DomainModels/I2c/I2cOutputQueueReader.cpp"
    "M40_DomainModels/I2c/I2cInputQueueWriter.cpp"
    "M40_DomainModels/SevenSegmentsDisplays/SevenSegmentsDisplaysQueueReader.cpp"
    "M40_DomainModels/LedStrips/LedStrips.cpp"
    "M40_DomainModels/LedStrips/LedStripsQueueReader.cpp"
    "M40_DomainModels/Spi/MicroSdCard/MicroSdCard.cpp"
    "M40_DomainModels/Spi/SpiOutputQueueReader.cpp"
    "M40_DomainModels/Spi/SpiInputQueueWriter.cpp"
    "M40_DomainModels/I2c/DateTime/DateTime.cpp"
    "M40_DomainModels/PassiveBuzzer/PassiveBuzzer.cpp"
    "M40_DomainModels/PassiveBuzzer/PassiveBuzzerQueueReader.cpp"

    "M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.cpp"
    "M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.cpp"
    "M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.cpp"
    "M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.cpp"
    "M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.cpp"
    "M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.cpp"
    "M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.cpp"
    "M50_DeviceModels/Ws28xx/GrbBufferFiller.cpp"
    "M50_DeviceModels/DeviceModel.cpp"

    "M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.cpp"
    "M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerTaskDeviceDriversDelegate.cpp"
    "M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerDeviceDriver.cpp"
    "M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.cpp"
    "M60_DeviceDrivers/I2c/Mcp23017/Mcp23017DeviceDriver.cpp"
    "M60_DeviceDrivers/I2c/Mcp23017/Mcp23017EspInterruptHandler.cpp"
    "M60_DeviceDrivers/SevenSegmentsDisplays/Tm1637DeviceDriver.cpp"
    "M60_DeviceDrivers/SevenSegmentsDisplays/SevenSegmentsDisplaysTaskDeviceDriversDelegate.cpp"
    "M60_DeviceDrivers/I2c/I2cDeviceDriver.cpp"
    "M60_DeviceDrivers/I2c/I2cTaskDeviceDriversDelegate.cpp"
    "M60_DeviceDrivers/Spi/MicroSdCard/MicroSdCardDeviceDriver.cpp"
    "M60_DeviceDrivers/Spi/SpiDeviceDriver.cpp"
    "M60_DeviceDrivers/Spi/SpiTaskDeviceDriversDelegate.cpp"
    "M60_DeviceDrivers/Ws28xx/Ws28xxTaskDeviceDriversDelegate.cpp"
    "M60_DeviceDrivers/Ws28xx/Ws28xxDeviceDriver.cpp"
    "M60_DeviceDrivers/Ws28xx/Ws2812Rmt.cpp"
    "M60_DeviceDrivers/DeviceDriver.cpp"
    "M60_DeviceDrivers/TaskDeviceDriversDelegate.cpp"
    
    "M80_Services/Gpio/Gpio.cpp"
    "M80_Services/Gpio/EspGpio.cpp"
    "M80_Services/I2c/EspI2c.cpp"
    "M80_Services/I2c/I2c.cpp"
    "M80_Services/Spi/Spi.cpp"
    "M80_Services/Spi/EspSpi.cpp"
    "M80_Services/Nvs/Nvs.cpp"
    "M80_Services/Nvs/EspNvs.cpp"
    "M80_Services/Rmt/Rmt.cpp"
    "M80_Services/Rmt/EspRmt.cpp"
    "M80_Services/Random/Random.cpp"
    "M80_Services/Random/EspRandom.cpp"
    "M80_Services/Uart/Uart.cpp"
    "M80_Services/Uart/EspUart.cpp"
    "M80_Services/Pwm/Pwm.cpp"
    "M80_Services/Pwm/EspPwm.cpp"
    "M80_Services/Service.cpp"

    "M81_RtosServices/Rtos/EspRtos.cpp"
    "M81_RtosServices/Rtos/Rtos.cpp"
    "M81_RtosServices/RtosQueue/EspRtosQueue.cpp"
    "M81_RtosServices/RtosQueue/RtosQueue.cpp"
    "M81_RtosServices/RtosTask/EspRtosTask.cpp"
    "M81_RtosServices/RtosTask/RtosTask.cpp"

    "M90_Utilities/algorithm/Algorithm.cpp"
    "M90_Utilities/Assert/Assert.cpp"
    "M90_Utilities/Container/ContainerUtilities.cpp"
    "M90_Utilities/Dirty/Dirty.cpp"
    "M90_Utilities/Dirty/IDirty.cpp"
    "M90_Utilities/Initializable/Initializable.cpp"
    "M90_Utilities/Initializable/IInitializable.cpp"
    "M90_Utilities/Log/Log.cpp"
    "M90_Utilities/Math/MathUtilities.cpp"
    "M90_Utilities/String/StringUtilities.cpp"
    "M90_Utilities/Task/Task.cpp"
    "M90_Utilities/Time/TimeUtilities.cpp"
)

idf_component_register(
    SRCS ${COMPONENT_SRCS}
    INCLUDE_DIRS "."
    REQUIRES
        driver
        nvs_flash
)

target_compile_options(${COMPONENT_TARGET} PRIVATE 
    -Werror 
    -Wall 
    -Wextra 
    -Wshadow 
    -Wconversion 
    -Wsign-conversion
    -Wuninitialized
    -Werror=unused-variable
    -Wnull-dereference
    -Wformat=2
    -Wdouble-promotion
    -Wlogical-op
    -Wduplicated-cond
)
