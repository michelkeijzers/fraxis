# Host unit tests for fraxis. Build and run with:
#   cmake -S UnitTests -B UnitTests/build -DCMAKE_BUILD_TYPE=Release
#   cmake --build UnitTests/build --parallel
#   ctest --test-dir UnitTests/build --output-on-failure

cmake_minimum_required(VERSION 3.16)
project(fraxis_unit_tests CXX)

find_package(Threads REQUIRED)

option(FRAXIS_BUILD_SIMULATOR_TESTS "Build simulator host tests" OFF)
option(FRAXIS_ENABLE_SANITIZERS "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

# Optional hardware build flags, with the same names as main/CMakeLists.txt.
# Set a flag to ON/1 or OFF/0. Leave it empty to use the BuildFlags.hpp default.
set(FRAXIS_BUILD_FLAG_DEFINITIONS)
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
            list(APPEND FRAXIS_BUILD_FLAG_DEFINITIONS ${FRAXIS_FLAG}=1)
        else()
            list(APPEND FRAXIS_BUILD_FLAG_DEFINITIONS ${FRAXIS_FLAG}=0)
        endif()
    endif()
endforeach()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(MAIN_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../main)
set(SIMULATOR_UNIT_TESTS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../Simulator/UnitTests)

if(FRAXIS_ENABLE_SANITIZERS)
    if(MSVC)
        message(FATAL_ERROR "Sanitizers are not supported with MSVC in this project")
    endif()
    add_compile_options(
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
        -fno-sanitize-recover=undefined
    )
    add_link_options(-fsanitize=address,undefined)
endif()

# Production sources that are platform independent and can run on the host.
# ESP-IDF bound sources (Esp* implementations, FreeRTOS based tasks and Log)
# and the platform specific simulator backends (M70 and M71) are intentionally
# not part of this list. The shared simulator (M72) and host services are
# included so the host compiler checks them.
set(PRODUCTION_SOURCES
    "${MAIN_DIR}/M00_System/DeviceSettingsValidator.cpp"
    "${MAIN_DIR}/M00_System/DiagnosticsManager.cpp"
    "${MAIN_DIR}/M00_System/Queues/DiagnosticsQueueReader.cpp"
    "${MAIN_DIR}/M00_System/Queues/DiagnosticsQueueWriter.cpp"
    "${MAIN_DIR}/M00_System/Tasks/DiagnosticsTask.cpp"
    "${MAIN_DIR}/M00_System/WatchDog.cpp"
    "${MAIN_DIR}/M20_Applications/Games/Highscore.cpp"
    "${MAIN_DIR}/M20_Applications/Games/Highscores.cpp"
    "${MAIN_DIR}/M20_Applications/Settings/Presets.cpp"
    "${MAIN_DIR}/M20_Applications/Settings/ApplicationFileSerializer.cpp"
    "${MAIN_DIR}/M20_Applications/Settings/SettingsSchemas.cpp"
    "${MAIN_DIR}/M78_DiagnosticsMonitor/DiagnosticsLineParser.cpp"
    "${MAIN_DIR}/M78_DiagnosticsMonitor/DiagnosticsModel.cpp"
    "${MAIN_DIR}/M78_DiagnosticsMonitor/DiagnosticsCsvExporter.cpp"
    "${MAIN_DIR}/M78_DiagnosticsMonitor/DiagnosticsFilter.cpp"
    "${MAIN_DIR}/M30_Messages/Queue.cpp"
    "${MAIN_DIR}/M30_Messages/QueueProcessor.cpp"
    "${MAIN_DIR}/M30_Messages/Diagnostics/DiagnosticsQueue.cpp"
    "${MAIN_DIR}/M30_Messages/I2c/I2cInputQueue.cpp"
    "${MAIN_DIR}/M30_Messages/I2c/I2cOutputQueue.cpp"
    "${MAIN_DIR}/M30_Messages/I2s/I2sInputQueue.cpp"
    "${MAIN_DIR}/M30_Messages/I2s/I2sOutputQueue.cpp"
    "${MAIN_DIR}/M30_Messages/LedStrips/Color.cpp"
    "${MAIN_DIR}/M30_Messages/LedStrips/Position.cpp"
    "${MAIN_DIR}/M30_Messages/LedStrips/LedStripsQueue.cpp"
    "${MAIN_DIR}/M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.cpp"
    "${MAIN_DIR}/M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.cpp"
    "${MAIN_DIR}/M30_Messages/Spi/SpiInputQueue.cpp"
    "${MAIN_DIR}/M30_Messages/Spi/SpiOutputQueue.cpp"
    "${MAIN_DIR}/M40_DomainModels/DomainModel.cpp"
    "${MAIN_DIR}/M40_DomainModels/LedStrips/LedStripsDomainModel.cpp"
    "${MAIN_DIR}/M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModel.cpp"
    "${MAIN_DIR}/M10_Composition/ServicesContext.cpp"
    "${MAIN_DIR}/M10_Composition/UtilitiesContext.cpp"
    "${MAIN_DIR}/M20_Applications/Inputs/ButtonStateMachine.cpp"
    "${MAIN_DIR}/M20_Applications/Inputs/InputManager.cpp"
    "${MAIN_DIR}/M20_Applications/Inputs/InputProfiles.cpp"
    "${MAIN_DIR}/M20_Applications/Inputs/JoystickDirectionResolver.cpp"
    "${MAIN_DIR}/M20_Applications/IEventListener.cpp"
    "${MAIN_DIR}/M40_DomainModels/I2c/IoPins/PhysicalInputs.cpp"
    "${MAIN_DIR}/M50_DeviceModels/DeviceModel.cpp"
    "${MAIN_DIR}/M50_DeviceModels/Ws28xx/GrbBufferFiller.cpp"
    "${MAIN_DIR}/M60_DeviceDrivers/DeviceDriver.cpp"
    "${MAIN_DIR}/M60_DeviceDrivers/TaskDeviceDriversDelegate.cpp"
    "${MAIN_DIR}/M60_DeviceDrivers/I2c/Mcp23017/HostInterruptHandler.cpp"
    "${MAIN_DIR}/M60_DeviceDrivers/I2c/Mcp23017/Mcp23017DeviceDriver.cpp"
    "${MAIN_DIR}/M72_SharedSimulator/SimulatorScreen.cpp"
    "${MAIN_DIR}/M72_SharedSimulator/SimulatorTouchRouter.cpp"
    "${MAIN_DIR}/M72_SharedSimulator/Components/PassiveBuzzerWaveform.cpp"
    "${MAIN_DIR}/M72_SharedSimulator/Components/SimAtariJoystick.cpp"
    "${MAIN_DIR}/M72_SharedSimulator/Components/SimButton.cpp"
    "${MAIN_DIR}/M72_SharedSimulator/Components/SimBuzzerAudio.cpp"
    "${MAIN_DIR}/M72_SharedSimulator/Components/SimLcd2004.cpp"
    "${MAIN_DIR}/M72_SharedSimulator/Components/SimLed.cpp"
    "${MAIN_DIR}/M72_SharedSimulator/Components/SimLedStrips.cpp"
    "${MAIN_DIR}/M72_SharedSimulator/Components/SimPassiveBuzzer.cpp"
    "${MAIN_DIR}/M72_SharedSimulator/Components/SimTm1637.cpp"
    "${MAIN_DIR}/M80_Services/Service.cpp"
    "${MAIN_DIR}/M80_Services/NvsService/NvsService.cpp"
    "${MAIN_DIR}/M80_Services/NvsService/HostNvsService.cpp"
    "${MAIN_DIR}/M80_Services/GpioService/GpioService.cpp"
    "${MAIN_DIR}/M80_Services/GpioService/HostGpioService.cpp"
    "${MAIN_DIR}/M80_Services/I2cService/I2cService.cpp"
    "${MAIN_DIR}/M80_Services/I2cService/HostI2cService.cpp"
    "${MAIN_DIR}/M80_Services/I2sService/I2sService.cpp"
    "${MAIN_DIR}/M80_Services/I2sService/HostI2sService.cpp"
    "${MAIN_DIR}/M80_Services/PwmService/PwmService.cpp"
    "${MAIN_DIR}/M80_Services/PwmService/HostPwmService.cpp"
    "${MAIN_DIR}/M80_Services/RandomService/RandomService.cpp"
    "${MAIN_DIR}/M80_Services/RandomService/HostRandomService.cpp"
    "${MAIN_DIR}/M80_Services/RmtService/RmtService.cpp"
    "${MAIN_DIR}/M80_Services/RmtService/HostRmtService.cpp"
    "${MAIN_DIR}/M80_Services/SpiService/SpiService.cpp"
    "${MAIN_DIR}/M80_Services/SpiService/HostSpiService.cpp"
    "${MAIN_DIR}/M80_Services/UartService/UartService.cpp"
    "${MAIN_DIR}/M80_Services/UartService/HostUartService.cpp"
    "${MAIN_DIR}/M81_RtosServices/RtosQueue/RtosQueue.cpp"
    "${MAIN_DIR}/M81_RtosServices/RtosQueue/HostRtosQueue.cpp"
    "${MAIN_DIR}/M81_RtosServices/RtosService/RtosService.cpp"
    "${MAIN_DIR}/M81_RtosServices/RtosService/HostRtosService.cpp"
    "${MAIN_DIR}/M81_RtosServices/RtosTask/RtosTask.cpp"
    "${MAIN_DIR}/M81_RtosServices/RtosTask/HostRtosTask.cpp"
    "${MAIN_DIR}/M90_Utilities/Algorithm/Algorithm.cpp"
    "${MAIN_DIR}/M90_Utilities/Assert/Assert.cpp"
    "${MAIN_DIR}/M90_Utilities/Container/ContainerUtilities.cpp"
    "${MAIN_DIR}/M90_Utilities/Dirty/Dirty.cpp"
    "${MAIN_DIR}/M90_Utilities/Initializable/Initializable.cpp"
    "${MAIN_DIR}/M90_Utilities/Math/MathUtilities.cpp"
    "${MAIN_DIR}/M90_Utilities/String/StringUtilities.cpp"
    "${MAIN_DIR}/M90_Utilities/Task/Task.cpp"
    "${MAIN_DIR}/M90_Utilities/Time/TimeUtilities.cpp"
)

set(TEST_SOURCES
    M00_System/DeviceSettingsValidatorTests.cpp
    M00_System/DiagnosticsManagerTests.cpp
    M00_System/DiagnosticsQueueTests.cpp
    M00_System/DiagnosticsTaskTests.cpp
    M00_System/WatchDogTests.cpp
    M78_DiagnosticsMonitor/DiagnosticsLineParserTests.cpp
    M78_DiagnosticsMonitor/DiagnosticsModelTests.cpp
    M78_DiagnosticsMonitor/DiagnosticsCsvExporterTests.cpp
    M78_DiagnosticsMonitor/DiagnosticsFilterTests.cpp
    M10_Composition/ServicesContextTests.cpp
    M10_Composition/UtilitiesContextTests.cpp
    M20_Applications/Inputs/ButtonStateMachineTests.cpp
    M20_Applications/Inputs/InputManagerTests.cpp
    M20_Applications/Inputs/InputProfilesTests.cpp
    M20_Applications/Inputs/JoystickDirectionResolverTests.cpp
    M20_Applications/SettingsTests.cpp
    M30_Messages/ColorTests.cpp
    M30_Messages/PositionTests.cpp
    M30_Messages/QueueMessageTests.cpp
    M30_Messages/QueueTests.cpp
    M40_DomainModels/DomainModelTests.cpp
    M40_DomainModels/LedStripsDomainModelTests.cpp
    M40_DomainModels/Tm1637DomainModelTests.cpp
    M50_DeviceModels/DeviceModelTests.cpp
    M50_DeviceModels/GrbBufferFillerTests.cpp
    M60_DeviceDrivers/DeviceDriverTests.cpp
    M72_SharedSimulator/PassiveBuzzerWaveformTests.cpp
    M80_Services/ServiceTests.cpp
    M80_Services/NvsServiceTests.cpp
    M81_RtosServices/RtosServicesTests.cpp
    M90_Utilities/AlgorithmTests.cpp
    M90_Utilities/AssertTests.cpp
    M90_Utilities/ContainerUtilitiesTests.cpp
    M90_Utilities/DirtyAndInitializableTests.cpp
    M90_Utilities/MathUtilitiesTests.cpp
    M90_Utilities/StringUtilitiesTests.cpp
    M90_Utilities/TimeUtilitiesTests.cpp
)

add_executable(fraxis_unit_tests
    ${PRODUCTION_SOURCES}
    Main.cpp
    ${TEST_SOURCES}
)

target_include_directories(fraxis_unit_tests PRIVATE
    "${MAIN_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(fraxis_unit_tests PRIVATE Threads::Threads)

if(FRAXIS_BUILD_FLAG_DEFINITIONS)
    target_compile_definitions(fraxis_unit_tests PRIVATE
        ${FRAXIS_BUILD_FLAG_DEFINITIONS})
endif()

if(MSVC)
    target_compile_options(fraxis_unit_tests PRIVATE /W4)
else()
    target_compile_options(fraxis_unit_tests PRIVATE -Wall -Wextra)
endif()

# Host tests for the ESP NVS implementation, compiled against minimal fake
# ESP-IDF headers so the real EspNvsService.cpp is exercised.
set(ESP_NVS_TEST_SOURCES
    M80_Services/EspNvsServiceTests.cpp
)

add_executable(fraxis_esp_nvs_tests
    "${MAIN_DIR}/M80_Services/Service.cpp"
    "${MAIN_DIR}/M80_Services/NvsService/NvsService.cpp"
    "${MAIN_DIR}/M80_Services/NvsService/EspNvsService.cpp"
    Main.cpp
    ${ESP_NVS_TEST_SOURCES}
)

target_compile_definitions(fraxis_esp_nvs_tests PRIVATE ESP_PLATFORM=1)

target_include_directories(fraxis_esp_nvs_tests BEFORE PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/FakeEspIdf"
)

target_include_directories(fraxis_esp_nvs_tests PRIVATE
    "${MAIN_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

if(MSVC)
    target_compile_options(fraxis_esp_nvs_tests PRIVATE /W4)
else()
    target_compile_options(fraxis_esp_nvs_tests PRIVATE -Wall -Wextra)
endif()

enable_testing()

# Register each TEST(Suite, Name) case as its own CTest test. The test binary
# accepts a "Suite.Name" argument to run only that case.
set(REGISTERED_TESTS)
foreach(test_source IN LISTS TEST_SOURCES)
    file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/${test_source}" test_lines
        REGEX "^[ \t]*TEST\\([ \t]*[A-Za-z0-9_]+[ \t]*,[ \t]*[A-Za-z0-9_]+[ \t]*\\)")
    foreach(test_line IN LISTS test_lines)
        if(test_line MATCHES "TEST\\([ \t]*([A-Za-z0-9_]+)[ \t]*,[ \t]*([A-Za-z0-9_]+)[ \t]*\\)")
            set(test_full_name "${CMAKE_MATCH_1}.${CMAKE_MATCH_2}")
            add_test(NAME "${test_full_name}"
                COMMAND $<TARGET_FILE:fraxis_unit_tests> "${test_full_name}")
            list(APPEND REGISTERED_TESTS "${test_full_name}")
        endif()
    endforeach()
endforeach()

list(LENGTH REGISTERED_TESTS registered_test_count)
if(registered_test_count EQUAL 0)
    message(FATAL_ERROR "No unit tests were found in TEST_SOURCES")
endif()

set(ESP_NVS_REGISTERED_TESTS)
foreach(test_source IN LISTS ESP_NVS_TEST_SOURCES)
    file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/${test_source}" test_lines
        REGEX "^[ \\t]*TEST\\([ \\t]*[A-Za-z0-9_]+[ \\t]*,[ \\t]*[A-Za-z0-9_]+[ \\t]*\\)")
    foreach(test_line IN LISTS test_lines)
        if(test_line MATCHES "TEST\\([ \\t]*([A-Za-z0-9_]+)[ \\t]*,[ \\t]*([A-Za-z0-9_]+)[ \\t]*\\)")
            set(test_full_name "${CMAKE_MATCH_1}.${CMAKE_MATCH_2}")
            add_test(NAME "${test_full_name}"
                COMMAND $<TARGET_FILE:fraxis_esp_nvs_tests> "${test_full_name}")
            list(APPEND ESP_NVS_REGISTERED_TESTS "${test_full_name}")
        endif()
    endforeach()
endforeach()

list(LENGTH ESP_NVS_REGISTERED_TESTS esp_nvs_test_count)
if(esp_nvs_test_count EQUAL 0)
    message(FATAL_ERROR "No ESP NVS unit tests were found")
endif()

if(FRAXIS_BUILD_SIMULATOR_TESTS)
    find_package(GTest REQUIRED)

    set(SIMULATOR_PRODUCTION_SOURCES
        "${MAIN_DIR}/M00_System/Tasks/PassiveBuzzerTask.cpp"
        "${MAIN_DIR}/M10_Composition/PassiveBuzzer/PassiveBuzzerContext.cpp"
        "${MAIN_DIR}/M20_Applications/ApplicationArena.cpp"
        "${MAIN_DIR}/M20_Applications/ApplicationsFactory.cpp"
        "${MAIN_DIR}/M20_Applications/ApplicationsManager.cpp"
        "${MAIN_DIR}/M20_Applications/ApplicationsTask.cpp"
        "${MAIN_DIR}/M20_Applications/Applications/Application.cpp"
        "${MAIN_DIR}/M20_Applications/Applications/ApplicationsInfo.cpp"
        "${MAIN_DIR}/M20_Applications/Applications/IApplication.cpp"
        "${MAIN_DIR}/M20_Applications/Applications/Send.cpp"
        "${MAIN_DIR}/M20_Applications/Games/Game.cpp"
        "${MAIN_DIR}/M20_Applications/Games/HighscoresRepository.cpp"
        "${MAIN_DIR}/M20_Applications/IEventListener.cpp"
        "${MAIN_DIR}/M20_Applications/Inputs/InputProfiles.cpp"
        "${MAIN_DIR}/M20_Applications/Inputs/JoystickDirectionResolver.cpp"
        "${MAIN_DIR}/M20_Applications/IoStates/ButtonState.cpp"
        "${MAIN_DIR}/M20_Applications/IoStates/IoStates.cpp"
        "${MAIN_DIR}/M20_Applications/IoStates/JoystickState.cpp"
        "${MAIN_DIR}/M20_Applications/Nvs/NvsApplicationsInfo.cpp"
        "${MAIN_DIR}/M20_Applications/Nvs/NvsSettings.cpp"
        "${MAIN_DIR}/M20_Applications/Queues/I2cInputQueueReader.cpp"
        "${MAIN_DIR}/M20_Applications/Queues/I2cOutputQueueWriter.cpp"
        "${MAIN_DIR}/M20_Applications/Queues/LedStripsQueueWriter.cpp"
        "${MAIN_DIR}/M20_Applications/Queues/PassiveBuzzerQueueWriter.cpp"
        "${MAIN_DIR}/M20_Applications/Queues/QueueWriters.cpp"
        "${MAIN_DIR}/M20_Applications/Queues/SevenSegmentsDisplaysQueueWriter.cpp"
        "${MAIN_DIR}/M20_Applications/Queues/SpiInputQueueReader.cpp"
        "${MAIN_DIR}/M20_Applications/Queues/SpiOutputQueueWriter.cpp"
        "${MAIN_DIR}/M20_Applications/Utilities/Utility.cpp"
        "${MAIN_DIR}/M21_Games/Pong/Pong.cpp"
        "${MAIN_DIR}/M22_Demos/ColorPatterns/ColorPatterns.cpp"
        "${MAIN_DIR}/M24_Utilities/AutoRun/AutoRun.cpp"
        "${MAIN_DIR}/M40_DomainModels/PassiveBuzzer/PassiveBuzzerDomainModel.cpp"
        "${MAIN_DIR}/M40_DomainModels/PassiveBuzzer/PassiveBuzzerQueueReader.cpp"
        "${MAIN_DIR}/M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModel.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerDeviceDriver.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerTaskDeviceDriversDelegate.cpp"
        "${MAIN_DIR}/M27_Menu/MenuApplication.cpp"
        "${MAIN_DIR}/M27_Menu/Renderer/Renderer.cpp"
        "${MAIN_DIR}/M27_Menu/Renderer/StatesRenderer.cpp"
        "${MAIN_DIR}/M27_Menu/States/ApplicationModesStates.cpp"
        "${MAIN_DIR}/M27_Menu/States/ApplicationSelectionStates.cpp"
        "${MAIN_DIR}/M27_Menu/States/SystemSettingsStates.cpp"
        "${MAIN_DIR}/M27_Menu/States/HighscoresStates.cpp"
        "${MAIN_DIR}/M27_Menu/States/PlayerIdStates.cpp"
        "${MAIN_DIR}/M27_Menu/States/SettingsMenuStates.cpp"
        "${MAIN_DIR}/M27_Menu/States/SettingsStates.cpp"
        "${MAIN_DIR}/M27_Menu/States/States.cpp"
        "${MAIN_DIR}/M90_Utilities/Task/Task.cpp"
        "${MAIN_DIR}/M00_System/Orchestrator.cpp"
        "${MAIN_DIR}/M00_System/Tasks/I2cTask.cpp"
        "${MAIN_DIR}/M00_System/Tasks/LedStripsTask.cpp"
        "${MAIN_DIR}/M00_System/Tasks/SevenSegmentsDisplaysTask.cpp"
        "${MAIN_DIR}/M00_System/Tasks/SpiTask.cpp"
        "${MAIN_DIR}/M10_Composition/Applications/ApplicationsContext.cpp"
        "${MAIN_DIR}/M10_Composition/Applications/ApplicationsTaskBuilder.cpp"
        "${MAIN_DIR}/M10_Composition/Builder.cpp"
        "${MAIN_DIR}/M10_Composition/Context.cpp"
        "${MAIN_DIR}/M10_Composition/Diagnostics/DiagnosticsContext.cpp"
        "${MAIN_DIR}/M10_Composition/Diagnostics/DiagnosticsTaskBuilder.cpp"
        "${MAIN_DIR}/M10_Composition/I2c/I2cContext.cpp"
        "${MAIN_DIR}/M10_Composition/I2c/I2cTaskBuilder.cpp"
        "${MAIN_DIR}/M10_Composition/LedStrips/LedStripsContext.cpp"
        "${MAIN_DIR}/M10_Composition/LedStrips/LedStripsTaskBuilder.cpp"
        "${MAIN_DIR}/M10_Composition/PassiveBuzzer/PassiveBuzzerTaskBuilder.cpp"
        "${MAIN_DIR}/M10_Composition/SevenSegmentsDisplays/SevenSegmentsDisplaysContext.cpp"
        "${MAIN_DIR}/M10_Composition/SevenSegmentsDisplays/SevenSegmentsDisplaysTaskBuilder.cpp"
        "${MAIN_DIR}/M10_Composition/Spi/SpiContext.cpp"
        "${MAIN_DIR}/M10_Composition/Spi/SpiTaskBuilder.cpp"
        "${MAIN_DIR}/M10_Composition/WindowsBuilder.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2c/DateTime/DateTimeDomainModel.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2c/I2cInputQueueWriter.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2c/I2cOutputQueueReader.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2c/IoPins/IoPinsDomainModel.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2c/IoPins/Joystick.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2c/IoPins/Led.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2c/IoPins/SystemButton.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2s/I2s.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2s/I2sDac/I2sDac.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2s/I2sInputQueueWriter.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2s/I2sMicrophone/I2sMicrophone.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2s/I2sMixer/I2sMixer.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2s/I2sOutputQueueReader.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2s/SdCardI2s/SdCardI2s.cpp"
        "${MAIN_DIR}/M40_DomainModels/I2s/WavFile.cpp"
        "${MAIN_DIR}/M40_DomainModels/LedStrips/LedStripsQueueReader.cpp"
        "${MAIN_DIR}/M40_DomainModels/SevenSegmentsDisplays/SevenSegmentsDisplaysQueueReader.cpp"
        "${MAIN_DIR}/M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModel.cpp"
        "${MAIN_DIR}/M40_DomainModels/Spi/SpiInputQueueWriter.cpp"
        "${MAIN_DIR}/M40_DomainModels/Spi/SpiOutputQueueReader.cpp"
        "${MAIN_DIR}/M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModel.cpp"
        "${MAIN_DIR}/M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModel.cpp"
        "${MAIN_DIR}/M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.cpp"
        "${MAIN_DIR}/M50_DeviceModels/I2s/I2sDeviceModel.cpp"
        "${MAIN_DIR}/M50_DeviceModels/I2s/Inmp1441/Inmp1441DeviceModel.cpp"
        "${MAIN_DIR}/M50_DeviceModels/I2s/Max53987a/Max53987aDeviceModel.cpp"
        "${MAIN_DIR}/M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.cpp"
        "${MAIN_DIR}/M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.cpp"
        "${MAIN_DIR}/M50_DeviceModels/Ws28xx/Ws28xxDeviceModel.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriver.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/I2c/I2cDeviceDriver.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/I2c/I2cTaskDeviceDriversDelegate.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/I2s/I2sDeviceDriver.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/I2s/I2sTaskDeviceDriversDelegate.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/I2s/Inmp1441/Inmp1441DeviceDriver.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/I2s/Max53987a/Max53987aDeviceDriver.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/SevenSegmentsDisplays/SevenSegmentsDisplaysTaskDeviceDriversDelegate.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/SevenSegmentsDisplays/Tm1637DeviceDriver.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/Spi/MicroSdCard/MicroSdCardDeviceDriver.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/Spi/SpiDeviceDriver.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/Spi/SpiTaskDeviceDriversDelegate.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/Ws28xx/Ws2812Rmt.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/Ws28xx/Ws28xxDeviceDriver.cpp"
        "${MAIN_DIR}/M60_DeviceDrivers/Ws28xx/Ws28xxTaskDeviceDriversDelegate.cpp"
        "${MAIN_DIR}/M90_Utilities/Dirty/IDirty.cpp"
        "${MAIN_DIR}/M90_Utilities/Initializable/IInitializable.cpp"
        "${MAIN_DIR}/M90_Utilities/Log/Log.cpp"
        "${MAIN_DIR}/M90_Utilities/Math/BitUtilities.cpp"
    )

    set(SIMULATOR_TEST_SOURCES
        "${SIMULATOR_UNIT_TESTS_DIR}/M10_Composition/PassiveBuzzer/PassiveBuzzerContextTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/ApplicationArenaTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/ApplicationsManagerTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/ApplicationsFactoryTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/ApplicationsTaskTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/Applications/ApplicationTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/Applications/ApplicationsInfoTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/Applications/SendTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/Games/HighscoreTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/IoStates/IoStatesTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/Nvs/NvsApplicationsInfoTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/Nvs/NvsSettingsTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/Queues/I2cInputQueueReaderTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M20_Applications/Queues/QueueWriterTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M21_Games/Pong/PongTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M22_Demos/ColorPatterns/ColorPatternsTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M24_Utilities/AutoRun/AutoRunTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/PassiveBuzzer/PassiveBuzzerDeviceDriverTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M27_Menu/MenuApplicationTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M27_Menu/MenuFlowTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M27_Menu/Renderer/RendererTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M27_Menu/Renderer/StatesRendererTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M27_Menu/States/ApplicationModesStatesTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M27_Menu/States/ApplicationSelectionStatesTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M27_Menu/States/SystemSettingsStatesTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M27_Menu/States/SettingsMenuStatesTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M27_Menu/States/SettingsStatesTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M27_Menu/States/StatesTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M00_System/DeviceSettingsValidatorTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M00_System/DiagnosticsManagerTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M00_System/DiagnosticsQueueTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M00_System/OrchestratorTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M00_System/WatchDogTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M10_Composition/ApplicationsContextTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M10_Composition/BuilderTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M10_Composition/ContextTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M10_Composition/DiagnosticsContextTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M10_Composition/I2cContextTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M10_Composition/LedStripsContextTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M10_Composition/PassiveBuzzerContextTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M10_Composition/ServicesContextTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M10_Composition/SevenSegmentsDisplaysContextTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M10_Composition/SpiContextTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M10_Composition/UtilitiesContextTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M30_Messages/ColorTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M30_Messages/PositionTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M30_Messages/QueueMessageTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M30_Messages/QueueTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/DomainModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/I2c/DateTime/DateTimeModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/I2c/I2cQueueTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/I2c/IoPins/IoPinsTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/I2s/I2sDomainModelsTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/I2s/I2sQueuesTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/I2s/WavFileTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/LedStrips/LedStripsDomainModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/LedStrips/LedStripsQueueReaderTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/PassiveBuzzer/PassiveBuzzerDomainModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/PassiveBuzzer/PassiveBuzzerQueueReaderTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/SevenSegmentsDisplays/SevenSegmentsDisplaysQueueReaderTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/SevenSegmentsDisplays/Tm1637DomainModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/Spi/MicroSdCard/MicroSdCardDomainModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M40_DomainModels/Spi/SpiQueueTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M50_DeviceModels/DeviceModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M50_DeviceModels/I2c/Ds3231/Ds3231DeviceModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M50_DeviceModels/I2c/Lcd2004/Lcd2004DeviceModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M50_DeviceModels/I2s/I2sDeviceModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M50_DeviceModels/PassiveBuzzer/PassiveBuzzerDeviceModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M50_DeviceModels/Ws28xx/GrbBufferFillerTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M50_DeviceModels/Ws28xx/Ws28xxDeviceModelTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/DeviceDriverTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/I2c/Ds3231/Ds3231DeviceDriverTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/I2c/I2cDeviceDriverTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/I2c/I2cTaskDeviceDriversDelegateTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriverTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/I2c/Mcp23017/Mcp23017DeviceDriverTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/I2c/Tm1637/Tm1637DeviceDriverTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/I2s/I2sDeviceDriverTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/Spi/MicroSdCard/MicroSdCardDeviceDriverTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/Spi/SpiDeviceDriverTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/Spi/SpiTaskDeviceDriversDelegateTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/Ws28xx/Ws2812RmtTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/Ws28xx/Ws28xxDeviceDriverTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M60_DeviceDrivers/Ws28xx/Ws28xxTaskDeviceDriversDelegateTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M80_Services/Gpio/GpioTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M80_Services/I2c/I2cTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M80_Services/I2s/I2sTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M80_Services/Nvs/NvsTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M80_Services/Pwm/PwmTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M80_Services/Random/RandomTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M80_Services/Rmt/RmtTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M80_Services/Service/ServiceTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M80_Services/Spi/SpiTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M80_Services/Uart/UartTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M81_RtosServices/RtosQueue/RtosQueueTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M81_RtosServices/RtosService/RtosServiceTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M81_RtosServices/RtosTask/RtosTaskTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M90_Utilities/Algorithm/AlgorithmTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M90_Utilities/Assert/AssertTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M90_Utilities/Container/ContainerUtilitiesTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M90_Utilities/Dirty/DirtyTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M90_Utilities/Initializable/InitializableTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M90_Utilities/Log/LogTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M90_Utilities/Math/BitUtilitiesTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M90_Utilities/Math/MathUtilitiesTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M90_Utilities/String/StringUtilitiesTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M90_Utilities/Task/TaskTests.cpp"
        "${SIMULATOR_UNIT_TESTS_DIR}/M90_Utilities/Time/TimeUtilitiesTests.cpp"
    )

    add_executable(fraxis_simulator_tests
        ${PRODUCTION_SOURCES}
        ${SIMULATOR_PRODUCTION_SOURCES}
        ${SIMULATOR_TEST_SOURCES}
    )

    target_include_directories(fraxis_simulator_tests PRIVATE
        "${MAIN_DIR}"
        "${SIMULATOR_UNIT_TESTS_DIR}"
    )

    target_link_libraries(fraxis_simulator_tests PRIVATE GTest::gtest_main Threads::Threads)

    if(FRAXIS_BUILD_FLAG_DEFINITIONS)
        target_compile_definitions(fraxis_simulator_tests PRIVATE
            ${FRAXIS_BUILD_FLAG_DEFINITIONS})
    endif()

    if(MSVC)
        target_compile_options(fraxis_simulator_tests PRIVATE /W4)
    else()
        target_compile_options(fraxis_simulator_tests PRIVATE -Wall -Wextra)
    endif()

    set(SIMULATOR_REGISTERED_TESTS)
    foreach(test_source IN LISTS SIMULATOR_TEST_SOURCES)
        file(STRINGS "${test_source}" test_lines
            REGEX "^[ \\t]*TEST(_F)?\\([ \\t]*[A-Za-z0-9_]+[ \\t]*,[ \\t]*[A-Za-z0-9_]+[ \\t]*\\)")
        foreach(test_line IN LISTS test_lines)
            if(test_line MATCHES "^[ \\t]*TEST(_F)?\\([ \\t]*([A-Za-z0-9_]+)[ \\t]*,[ \\t]*([A-Za-z0-9_]+)[ \\t]*\\)")
                set(test_full_name "${CMAKE_MATCH_2}.${CMAKE_MATCH_3}")
                # The Windows timer test is only compiled on MSVC.
                if(NOT MSVC AND test_full_name STREQUAL "TimeUtilitiesTest.WindowsHighResolutionTimerRestoresResolutionOnDestruction")
                    continue()
                endif()
                set(ctest_name "Simulator.${test_full_name}")
                add_test(NAME "${ctest_name}"
                    COMMAND $<TARGET_FILE:fraxis_simulator_tests> "--gtest_filter=${test_full_name}")
                set_tests_properties("${ctest_name}" PROPERTIES LABELS "simulator")
                list(APPEND SIMULATOR_REGISTERED_TESTS "${test_full_name}")
            endif()
        endforeach()
    endforeach()

    list(LENGTH SIMULATOR_REGISTERED_TESTS simulator_test_count)
    if(simulator_test_count EQUAL 0)
        message(FATAL_ERROR "No simulator unit tests were found")
    endif()
endif()
