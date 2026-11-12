cmake_minimum_required(VERSION 3.20)

# ============================================================
# Logger C Interface Library
# ============================================================
#
# Path:
#    workspace/ClusterHMI/logger/loggerCInterface
#
# Build Commands:
#    cmake -B build -DLOGGER_C_BUILD_STATIC=ON
#    cmake -B build -DLOGGER_C_BUILD_SHARED=ON
#    cmake -B build -DSYSROOT_DIR="C:/asrw_project/workspace/sysroot"
#
# ============================================================

project(loggerCInterface VERSION 1.0.0 LANGUAGES CXX)

# ============================================================
# Global Compiler Settings
# ============================================================

set(CMAKE_CXX_STANDARD 17 CACHE STRING "C++ Standard")
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================================
# Build Options
# ============================================================

option(LOGGER_C_BUILD_STATIC "Build Logger C Interface Static Library" OFF)
option(LOGGER_C_BUILD_SHARED "Build Logger C Interface Shared Library" ON)

option(HMI_BUILD_ALL "Build all HMI targets" ON)
option(ENABLE_QT_HMI "Deploy to Qt HMI" ON)
option(ENABLE_LUA_HMI "Deploy to Lua HMI" ON)
option(ENABLE_UNITY_HMI "Deploy to Unity HMI" ON)

if(HMI_BUILD_ALL)
    set(ENABLE_QT_HMI ON)
    set(ENABLE_LUA_HMI ON)
    set(ENABLE_UNITY_HMI ON)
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
    get_filename_component(WORKSPACE_ROOT "${CMAKE_SOURCE_DIR}/.." ABSOLUTE)
    set(SYSROOT_DIR "${WORKSPACE_ROOT}/sysroot" CACHE PATH "Path to sysroot directory" FORCE)
else()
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
    set(TARGET_PLATFORM "WINDOWS")
    set(PLATFORM_SYSTEM_LIBS ws2_32)

    if(MSVC)
        add_compile_options(/W3 /EHsc)
    endif()

elseif(QNX OR CMAKE_SYSTEM_NAME STREQUAL "QNX")

    add_compile_definitions(OS_QNX __QNX__ __QNXNTO__)
    set(TARGET_PLATFORM "QNX")
    set(PLATFORM_SYSTEM_LIBS slog2 socket m)
    add_compile_options(-Wall -Wextra -fPIC)

elseif(UNIX AND NOT APPLE)

    add_compile_definitions(OS_LINUX _GNU_SOURCE)
    set(TARGET_PLATFORM "LINUX")
    set(PLATFORM_SYSTEM_LIBS pthread dl m)
    add_compile_options(-Wall -Wextra -fPIC)

else()

    message(FATAL_ERROR
        "Unsupported platform: ${CMAKE_SYSTEM_NAME}. Supported platforms are Windows, Linux, and QNX.")

endif()

# ============================================================
# Build Target
# ============================================================

set(LOGGER_C_SOURCES
    LoggerCInterface.h
    LoggerCInterface.cpp
)

if(LOGGER_C_BUILD_STATIC)

    add_library(loggerCInterface STATIC ${LOGGER_C_SOURCES})

elseif(LOGGER_C_BUILD_SHARED)

    add_library(loggerCInterface SHARED ${LOGGER_C_SOURCES})
    target_compile_definitions(loggerCInterface PRIVATE LOGGER_C_EXPORTS)

else()

    message(FATAL_ERROR "Either LOGGER_C_BUILD_STATIC or LOGGER_C_BUILD_SHARED must be ON")

endif()

# ============================================================
# Compiler Configuration
# ============================================================

target_compile_features(loggerCInterface PUBLIC cxx_std_17)

# ============================================================
# Include Directories
# ============================================================

target_include_directories(loggerCInterface
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${SYSROOT_INCLUDE_DIR}
)

# ============================================================
# Link Dependencies
# ============================================================

target_link_libraries(loggerCInterface PUBLIC logger)

if(PLATFORM_SYSTEM_LIBS)
    target_link_libraries(loggerCInterface PRIVATE ${PLATFORM_SYSTEM_LIBS})
endif()

# ============================================================
# Deploy Header To Sysroot Include
# ============================================================

add_custom_command(TARGET loggerCInterface POST_BUILD

    COMMAND ${CMAKE_COMMAND} -E make_directory
        "${SYSROOT_INCLUDE_DIR}"

    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/LoggerCInterface.h"
        "${SYSROOT_INCLUDE_DIR}/LoggerCInterface.h"

)

# ============================================================
# Deploy Library To Qt HMI
# ============================================================

if(ENABLE_QT_HMI)

    add_custom_command(TARGET loggerCInterface POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E make_directory
            "${CMAKE_SOURCE_DIR}/deploy/qt_hmi/lib"

        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:loggerCInterface>
            "${CMAKE_SOURCE_DIR}/deploy/qt_hmi/lib"

    )

    if(WIN32 AND LOGGER_C_BUILD_SHARED)
        add_custom_command(TARGET loggerCInterface POST_BUILD

            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_LINKER_FILE:loggerCInterface>
                "${CMAKE_SOURCE_DIR}/deploy/qt_hmi/lib"

        )
    endif()

endif()

# ============================================================
# Deploy Library To Lua HMI
# ============================================================

if(ENABLE_LUA_HMI)

    add_custom_command(TARGET loggerCInterface POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E make_directory
            "${CMAKE_SOURCE_DIR}/deploy/lua_hmi/lib"

        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:loggerCInterface>
            "${CMAKE_SOURCE_DIR}/deploy/lua_hmi/lib"

    )

    if(WIN32 AND LOGGER_C_BUILD_SHARED)
        add_custom_command(TARGET loggerCInterface POST_BUILD

            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_LINKER_FILE:loggerCInterface>
                "${CMAKE_SOURCE_DIR}/deploy/lua_hmi/lib"

        )
    endif()

endif()

# ============================================================
# Deploy Library To Unity HMI
# ============================================================

if(ENABLE_UNITY_HMI)

    add_custom_command(TARGET loggerCInterface POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E make_directory
            "${CMAKE_SOURCE_DIR}/deploy/unity_hmi/lib"

        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:loggerCInterface>
            "${CMAKE_SOURCE_DIR}/deploy/unity_hmi/lib"

    )

    if(WIN32 AND LOGGER_C_BUILD_SHARED)
        add_custom_command(TARGET loggerCInterface POST_BUILD

            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_LINKER_FILE:loggerCInterface>
                "${CMAKE_SOURCE_DIR}/deploy/unity_hmi/lib"

        )
    endif()

endif()

# ============================================================
# Build Summary
# ============================================================

message(STATUS "")
message(STATUS "========================================")
message(STATUS "Logger C Interface Build Summary")
message(STATUS "========================================")
message(STATUS "CMAKE_BUILD_TYPE         = ${CMAKE_BUILD_TYPE}")
message(STATUS "CMAKE_CXX_STANDARD       = ${CMAKE_CXX_STANDARD}")
message(STATUS "TARGET_PLATFORM          = ${TARGET_PLATFORM}")
message(STATUS "PLATFORM_SYSTEM_LIBS     = ${PLATFORM_SYSTEM_LIBS}")
message(STATUS "LOGGER_C_BUILD_STATIC    = ${LOGGER_C_BUILD_STATIC}")
message(STATUS "LOGGER_C_BUILD_SHARED    = ${LOGGER_C_BUILD_SHARED}")
message(STATUS "----------------------------------------")
message(STATUS "HMI_BUILD_ALL            = ${HMI_BUILD_ALL}")
message(STATUS "ENABLE_QT_HMI            = ${ENABLE_QT_HMI}")
message(STATUS "ENABLE_LUA_HMI           = ${ENABLE_LUA_HMI}")
message(STATUS "ENABLE_UNITY_HMI         = ${ENABLE_UNITY_HMI}")
message(STATUS "----------------------------------------")
message(STATUS "SYSROOT_DIR              = ${SYSROOT_DIR}")
message(STATUS "SYSROOT_INCLUDE_DIR      = ${SYSROOT_INCLUDE_DIR}")
message(STATUS "SYSROOT_LIB_DIR          = ${SYSROOT_LIB_DIR}")
message(STATUS "CMAKE_SOURCE_DIR         = ${CMAKE_SOURCE_DIR}")
message(STATUS "CMAKE_CURRENT_SOURCE_DIR = ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "========================================")
message(STATUS "")