cmake_minimum_required(VERSION 3.20)

# ============================================================
# ClusterHMI Root Project
# ============================================================
#
# Path:
#    workspace/ClusterHMI/CMakeLists.txt
#
# Command Line Overrides:
#    cmake -B build -DSYSROOT_DIR="C:/asrw_project/workspace/sysroot"
#    cmake -B build -DHMI_BUILD_ALL=ON
#    cmake -B build -DENABLE_QT_HMI=ON -DENABLE_LUA_HMI=ON -DENABLE_UNITY_HMI=ON
#
# Supported Platforms:
#    Windows (MSVC / MinGW), Linux (GCC / Clang), QNX Neutrino (QCC)
# ============================================================

project(ClusterHMI VERSION 1.0.0 LANGUAGES C CXX)

# ============================================================
# Global Compiler Settings
# ============================================================

set(CMAKE_CXX_STANDARD 17 CACHE STRING "C++ Standard")
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11 CACHE STRING "C Standard")
set(CMAKE_C_STANDARD_REQUIRED ON)

# ============================================================
# Global Build Options
# ============================================================

option(HMI_BUILD_ALL "Build all HMI projects" ON)

option(ENABLE_QT_HMI    "Build Qt HMI"    OFF)
option(ENABLE_LUA_HMI   "Build Lua HMI"   ON)
option(ENABLE_UNITY_HMI "Build Unity HMI" OFF)

# Common Libraries Option
option(ENABLE_THEME_MANAGER "Build ThemeManager and Core Libraries" ON)

# ============================================================
# Build All Handling
# ============================================================

if(HMI_BUILD_ALL)
    set(ENABLE_QT_HMI    ON CACHE BOOL "Build Qt HMI" FORCE)
    set(ENABLE_LUA_HMI   ON CACHE BOOL "Build Lua HMI" FORCE)
    set(ENABLE_UNITY_HMI ON CACHE BOOL "Build Unity HMI" FORCE)
endif()

# ============================================================
# Sysroot Path Configuration
# ============================================================
# Can be overridden from command prompt:
#    cmake -B build -DSYSROOT_DIR="C:/asrw_project/workspace/sysroot"
#
# If not passed, defaults to: <workspace>/sysroot
# ============================================================

if(NOT DEFINED SYSROOT_DIR OR "${SYSROOT_DIR}" STREQUAL "")
    get_filename_component(WORKSPACE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
    set(SYSROOT_DIR "${WORKSPACE_ROOT}/sysroot" CACHE PATH "Path to sysroot directory" FORCE)
else()
    # Normalize user-passed path to absolute forward-slash format
    get_filename_component(SYSROOT_DIR "${SYSROOT_DIR}" ABSOLUTE)
    set(SYSROOT_DIR "${SYSROOT_DIR}" CACHE PATH "Path to sysroot directory" FORCE)
endif()

set(SYSROOT_INCLUDE_DIR "${SYSROOT_DIR}/usr/include" CACHE PATH "Sysroot include directory" FORCE)
set(SYSROOT_LIB_DIR     "${SYSROOT_DIR}/usr/lib"     CACHE PATH "Sysroot library directory" FORCE)

# ============================================================
# Platform Detection & OS Configuration (Windows, Linux, QNX)
# ============================================================

if(WIN32)

    add_compile_definitions(OS_WINDOWS WIN32_LEAN_AND_MEAN _CRT_SECURE_NO_WARNINGS)
    set(TARGET_PLATFORM "WINDOWS" CACHE STRING "Target Operating System" FORCE)
    set(PLATFORM_SYSTEM_LIBS ws2_32)

    # Export MSVC runtime settings across subprojects
    if(MSVC)
        add_compile_options(/W3 /EHsc)
    endif()

elseif(QNX OR CMAKE_SYSTEM_NAME STREQUAL "QNX")

    add_compile_definitions(OS_QNX __QNX__ __QNXNTO__)
    set(TARGET_PLATFORM "QNX" CACHE STRING "Target Operating System" FORCE)
    set(PLATFORM_SYSTEM_LIBS slog2 socket m)

    # QNX compiler flags (QCC / GCC)
    add_compile_options(-Wall -Wextra -fPIC)

elseif(UNIX AND NOT APPLE)

    add_compile_definitions(OS_LINUX _GNU_SOURCE)
    set(TARGET_PLATFORM "LINUX" CACHE STRING "Target Operating System" FORCE)
    set(PLATFORM_SYSTEM_LIBS pthread dl m)

    # Linux compilation flags
    add_compile_options(-Wall -Wextra -fPIC)

else()

    message(FATAL_ERROR
        "Unsupported platform: ${CMAKE_SYSTEM_NAME}. Supported platforms are Windows, Linux, and QNX.")

endif()

# Make platform system libraries globally available to subdirectories
set(PLATFORM_SYSTEM_LIBS "${PLATFORM_SYSTEM_LIBS}" CACHE STRING "Platform specific system link libraries" FORCE)

# ============================================================
# Common Include Directories
# ============================================================

include_directories(
    ${SYSROOT_INCLUDE_DIR}
)

link_directories(
    ${SYSROOT_LIB_DIR}
)

# ============================================================
# Core & Common Libraries
# ============================================================

if(ENABLE_THEME_MANAGER)
    add_subdirectory(themeManager)
    add_subdirectory(logger)
    add_subdirectory(vehicleDataManager)
    add_subdirectory(vehicleDataInterfacePlugin)
endif()

# ============================================================
# HMI Projects
# ============================================================

if(ENABLE_QT_HMI)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/qt_hmi/CMakeLists.txt")
        add_subdirectory(qt_hmi)
    endif()
endif()

if(ENABLE_LUA_HMI)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/lua_hmi/CMakeLists.txt")
        add_subdirectory(lua_hmi)
    endif()
endif()

if(ENABLE_UNITY_HMI)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/unity_hmi/CMakeLists.txt")
        add_subdirectory(unity_hmi)
    endif()
endif()

# ============================================================
# Build Summary (Prints All Configuration Variables)
# ============================================================

message(STATUS "")
message(STATUS "========================================")
message(STATUS "ClusterHMI Build Summary")
message(STATUS "========================================")
message(STATUS "CMAKE_BUILD_TYPE      = ${CMAKE_BUILD_TYPE}")
message(STATUS "CMAKE_CXX_STANDARD    = ${CMAKE_CXX_STANDARD}")
message(STATUS "CMAKE_C_STANDARD      = ${CMAKE_C_STANDARD}")
message(STATUS "TARGET_PLATFORM       = ${TARGET_PLATFORM}")
message(STATUS "PLATFORM_SYSTEM_LIBS  = ${PLATFORM_SYSTEM_LIBS}")
message(STATUS "----------------------------------------")
message(STATUS "HMI_BUILD_ALL         = ${HMI_BUILD_ALL}")
message(STATUS "ENABLE_QT_HMI         = ${ENABLE_QT_HMI}")
message(STATUS "ENABLE_LUA_HMI        = ${ENABLE_LUA_HMI}")
message(STATUS "ENABLE_UNITY_HMI      = ${ENABLE_UNITY_HMI}")
message(STATUS "ENABLE_THEME_MANAGER  = ${ENABLE_THEME_MANAGER}")
message(STATUS "----------------------------------------")
message(STATUS "SYSROOT_DIR           = ${SYSROOT_DIR}")
message(STATUS "SYSROOT_INCLUDE_DIR   = ${SYSROOT_INCLUDE_DIR}")
message(STATUS "SYSROOT_LIB_DIR       = ${SYSROOT_LIB_DIR}")
message(STATUS "========================================")
message(STATUS "")