# Host unit tests for fraxis. Build and run with:
#   cmake -S UnitTests -B UnitTests/build -DCMAKE_BUILD_TYPE=Release
#   cmake --build UnitTests/build --parallel
#   ctest --test-dir UnitTests/build --output-on-failure

cmake_minimum_required(VERSION 3.16)
project(fraxis_unit_tests CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(MAIN_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../main)

# Production sources that are platform independent and can run on the host.
# ESP-IDF bound sources (Esp* implementations, FreeRTOS based tasks, Log which
# includes Windows.h and M70_WindowsGdi) are intentionally not part of this list.
set(PRODUCTION_SOURCES
    "${MAIN_DIR}/M00_System/DeviceSettingsValidator.cpp"
    "${MAIN_DIR}/M00_System/DiagnosticsManager.cpp"
    "${MAIN_DIR}/M00_System/Queues/DiagnosticsQueueReader.cpp"
    "${MAIN_DIR}/M00_System/Queues/DiagnosticsQueueWriter.cpp"
    "${MAIN_DIR}/M00_System/WatchDog.cpp"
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
    "${MAIN_DIR}/M50_DeviceModels/DeviceModel.cpp"
    "${MAIN_DIR}/M50_DeviceModels/Ws28xx/GrbBufferFiller.cpp"
    "${MAIN_DIR}/M60_DeviceDrivers/DeviceDriver.cpp"
    "${MAIN_DIR}/M60_DeviceDrivers/TaskDeviceDriversDelegate.cpp"
    "${MAIN_DIR}/M80_Services/Service.cpp"
    "${MAIN_DIR}/M81_RtosServices/RtosQueue/RtosQueue.cpp"
    "${MAIN_DIR}/M81_RtosServices/RtosService/RtosService.cpp"
    "${MAIN_DIR}/M81_RtosServices/RtosTask/RtosTask.cpp"
    "${MAIN_DIR}/M90_Utilities/Algorithm/Algorithm.cpp"
    "${MAIN_DIR}/M90_Utilities/Assert/Assert.cpp"
    "${MAIN_DIR}/M90_Utilities/Container/ContainerUtilities.cpp"
    "${MAIN_DIR}/M90_Utilities/Dirty/Dirty.cpp"
    "${MAIN_DIR}/M90_Utilities/Initializable/Initializable.cpp"
    "${MAIN_DIR}/M90_Utilities/Math/MathUtilities.cpp"
    "${MAIN_DIR}/M90_Utilities/String/StringUtilities.cpp"
    "${MAIN_DIR}/M90_Utilities/Time/TimeUtilities.cpp"
)

set(TEST_SOURCES
    M00_System/DeviceSettingsValidatorTests.cpp
    M00_System/DiagnosticsManagerTests.cpp
    M00_System/DiagnosticsQueueTests.cpp
    M00_System/WatchDogTests.cpp
    M10_Composition/ServicesContextTests.cpp
    M10_Composition/UtilitiesContextTests.cpp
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
    M80_Services/ServiceTests.cpp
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

if(MSVC)
    target_compile_options(fraxis_unit_tests PRIVATE /W4)
else()
    target_compile_options(fraxis_unit_tests PRIVATE -Wall -Wextra)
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
