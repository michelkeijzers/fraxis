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

    "M10_Composition/Builder.cpp"
    "M10_Composition/EspBuilder.cpp"
    "M10_Composition/Applications/ApplicationsTaskBuilder.cpp"
    "M10_Composition/Diagnostics/DiagnosticsTaskBuilder.cpp"
    "M10_Composition/I2c/I2cTaskBuilder.cpp"
    "M10_Composition/LedStrips/LedStripsTaskBuilder.cpp"
    "M10_Composition/PassiveBuzzer/PassiveBuzzerTaskBuilder.cpp"
    "M10_Composition/SevenSegmentsDisplays/SevenSegmentsDisplaysTaskBuilder.cpp"
    "M10_Composition/Spi/SpiTaskBuilder.cpp"
    "M10_Composition/Context.cpp"
    "M10_Composition/ServicesContext.cpp"
    "M10_Composition/UtilitiesContext.cpp"
    "M10_Composition/Applications/ApplicationsContext.cpp"
    "M10_Composition/Diagnostics/DiagnosticsContext.cpp"
    "M10_Composition/I2c/I2cContext.cpp"
    "M10_Composition/LedStrips/LedStripsContext.cpp"
    "M10_Composition/PassiveBuzzer/PassiveBuzzerContext.cpp"
    "M10_Composition/SevenSegmentsDisplays/SevenSegmentsDisplaysContext.cpp"
    "M10_Composition/Spi/SpiContext.cpp"
    
    "M20_Applications/ApplicationsTask.cpp"
    "M20_Applications/ApplicationsManager.cpp"
    "M20_Applications/ApplicationsFactory.cpp"
    "M20_Applications/ApplicationArena.cpp"
    "M20_Applications/Applications/IApplication.cpp"
    "M20_Applications/Applications/Application.cpp"
    "M20_Applications/Applications/ApplicationsInfo.cpp"
    "M20_Applications/Applications/Send.cpp"
    "M20_Applications/Inputs/ButtonStateMachine.cpp"
    "M20_Applications/Inputs/InputManager.cpp"
    "M20_Applications/Inputs/InputProfiles.cpp"
    "M20_Applications/Inputs/JoystickDirectionResolver.cpp"
    "M20_Applications/Games/Game.cpp"
    "M20_Applications/Games/Highscore.cpp"
    "M20_Applications/Games/Highscores.cpp"
    "M20_Applications/Games/HighscoresRepository.cpp"
    "M20_Applications/Settings/Presets.cpp"
    "M20_Applications/Settings/ApplicationFileSerializer.cpp"
    "M20_Applications/Settings/SettingsSchemas.cpp"
    "M27_Menu/States/SettingsMenuStates.cpp"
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

    "M21_Games/Pong/Pong.cpp"
    "M22_Demos/ColorPatterns/ColorPatterns.cpp"
    
    "M24_Utilities/AutoRun/AutoRun.cpp"

    "M27_Menu/MenuApplication.cpp"
    "M27_Menu/States/States.cpp"
    "M27_Menu/States/SystemSettingsStates.cpp"
    "M27_Menu/States/ApplicationModesStates.cpp"
    "M27_Menu/States/ApplicationSelectionStates.cpp"
    "M27_Menu/States/HighscoresStates.cpp"
    "M27_Menu/States/PlayerIdStates.cpp"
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
    "M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModel.cpp"
    "M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.cpp"
    "M40_DomainModels/I2c/IoPins/IoPinsDomainModel.cpp"
    "M40_DomainModels/I2c/IoPins/PhysicalInputs.cpp"
    "M40_DomainModels/I2c/IoPins/Joystick.cpp"
    "M40_DomainModels/I2c/IoPins/Led.cpp"
    "M40_DomainModels/I2c/IoPins/SystemButton.cpp"
    "M40_DomainModels/I2c/I2cOutputQueueReader.cpp"
    "M40_DomainModels/I2c/I2cInputQueueWriter.cpp"
    "M40_DomainModels/SevenSegmentsDisplays/SevenSegmentsDisplaysQueueReader.cpp"
    "M40_DomainModels/LedStrips/LedStripsDomainModel.cpp"
    "M40_DomainModels/LedStrips/LedStripsQueueReader.cpp"
    "M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModel.cpp"
    "M40_DomainModels/Spi/SpiOutputQueueReader.cpp"
    "M40_DomainModels/Spi/SpiInputQueueWriter.cpp"
    "M40_DomainModels/I2c/DateTime/DateTimeDomainModel.cpp"
    "M40_DomainModels/PassiveBuzzer/PassiveBuzzerDomainModel.cpp"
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
    
    "M80_Services/GpioService/GpioService.cpp"
    "M80_Services/GpioService/EspGpioService.cpp"
    "M80_Services/I2cService/EspI2cService.cpp"
    "M80_Services/I2cService/I2cService.cpp"
    "M80_Services/SpiService/SpiService.cpp"
    "M80_Services/SpiService/EspSpiService.cpp"
    "M80_Services/NvsService/NvsService.cpp"
    "M80_Services/NvsService/EspNvsService.cpp"
    "M80_Services/RmtService/RmtService.cpp"
    "M80_Services/RmtService/EspRmtService.cpp"
    "M80_Services/RandomService/RandomService.cpp"
    "M80_Services/RandomService/EspRandomService.cpp"
    "M80_Services/UartService/UartService.cpp"
    "M80_Services/UartService/EspUartService.cpp"
    "M80_Services/PwmService/PwmService.cpp"
    "M80_Services/PwmService/EspPwmService.cpp"
    "M80_Services/Service.cpp"

    "M81_RtosServices/RtosService/EspRtosService.cpp"
    "M81_RtosServices/RtosService/RtosService.cpp"
    "M81_RtosServices/RtosQueue/EspRtosQueue.cpp"
    "M81_RtosServices/RtosQueue/RtosQueue.cpp"
    "M81_RtosServices/RtosTask/EspRtosTask.cpp"
    "M81_RtosServices/RtosTask/RtosTask.cpp"

    "M90_Utilities/Algorithm/Algorithm.cpp"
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
        esp_app_format
        nvs_flash
        fatfs
        sdmmc
)

execute_process(
    COMMAND git rev-parse --short HEAD
    WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
    OUTPUT_VARIABLE FRAXIS_GIT_COMMIT
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
)
if(NOT FRAXIS_GIT_COMMIT)
    set(FRAXIS_GIT_COMMIT "unknown")
endif()

target_compile_definitions(${COMPONENT_TARGET} PRIVATE
    FRAXIS_GIT_COMMIT="${FRAXIS_GIT_COMMIT}"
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

# Optional hardware build flags for a bare-board boot test.
# Set a flag to ON/1 or OFF/0. Leave it empty to use the default in
# M00_System/BuildFlags.hpp. All tasks keep running when a driver is disabled.
foreach(FRAXIS_FLAG IN ITEMS
    FRAXIS_BARE_BOARD_BOOT
    FRAXIS_DISABLE_LCD2004
    FRAXIS_DISABLE_MCP23017
    FRAXIS_DISABLE_DS3231
    FRAXIS_DISABLE_LED_STRIPS
    FRAXIS_DISABLE_TM1637
    FRAXIS_DISABLE_PASSIVE_BUZZER
    FRAXIS_DISABLE_MICRO_SD_CARD
    FRAXIS_DISABLE_HARDWARE_RETRIES
)
    set(${FRAXIS_FLAG} "" CACHE STRING
        "Set to ON or OFF; empty uses the BuildFlags.hpp default")
    if(NOT "${${FRAXIS_FLAG}}" STREQUAL "")
        if(${FRAXIS_FLAG})
            target_compile_definitions(${COMPONENT_TARGET} PRIVATE
                ${FRAXIS_FLAG}=1)
        else()
            target_compile_definitions(${COMPONENT_TARGET} PRIVATE
                ${FRAXIS_FLAG}=0)
        endif()
    endif()
endforeach()
