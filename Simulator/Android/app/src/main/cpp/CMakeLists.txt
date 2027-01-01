cmake_minimum_required(VERSION 3.22)
project(fraxis_simulator CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# main/ is six directories above app/src/main/cpp.
set(MAIN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../../../main")
if(NOT EXISTS "${MAIN_DIR}/M71_AndroidSimulator/JniBridge.cpp")
    message(FATAL_ERROR "MAIN_DIR does not point to main: ${MAIN_DIR}")
endif()

# Include the Android simulator (M71), the shared simulator (M72), the Host
# services (Host*.cpp and their base classes) and all other platform
# independent production code.
file(GLOB_RECURSE FRAXIS_SOURCES CONFIGURE_DEPENDS "${MAIN_DIR}/*.cpp")

# Exclude code for other platforms:
# - the Windows simulator (M70_WindowsSimulator)
# - ESP-IDF services, RTOS and interrupt handlers
# - Windows-only composition and timer files
# - the ESP-IDF application entry point
list(FILTER FRAXIS_SOURCES EXCLUDE REGEX "/M70_WindowsSimulator/")
list(FILTER FRAXIS_SOURCES EXCLUDE REGEX "/Esp[A-Za-z0-9_]*[.]cpp$")
list(FILTER FRAXIS_SOURCES EXCLUDE REGEX "/Mcp23017EspInterruptHandler[.]cpp$")
list(FILTER FRAXIS_SOURCES EXCLUDE REGEX "/Windows[A-Za-z0-9_]*[.]cpp$")
list(FILTER FRAXIS_SOURCES EXCLUDE REGEX "/M00_System/main[.]cpp$")

add_library(fraxis_simulator SHARED ${FRAXIS_SOURCES})

target_include_directories(fraxis_simulator PRIVATE "${MAIN_DIR}")

target_compile_options(fraxis_simulator PRIVATE -Wall -Wextra)

target_link_libraries(fraxis_simulator PRIVATE aaudio)
