cmake_minimum_required(VERSION 3.21)

# ============================================================
# ClusterHMI (Qt HMI Application)
# ============================================================
#
# Path:
#   workspace/ClusterHMI/qt_hmi
#
# Build Commands
#
# Windows:
#   cmake -B build && cmake --build build
#
# Linux:
#   cmake -B build && cmake --build build
#
# QNX:
#   cmake -B build && cmake --build build
#
# ============================================================

project(ClusterHMI VERSION 1.0.0 LANGUAGES CXX)

# ============================================================
# Compiler Standards
# ============================================================

set(CMAKE_CXX_STANDARD 17 CACHE STRING "C++ Standard")
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================================
# Workspace Paths
# ============================================================

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../deploy")

    get_filename_component(
        WORKSPACE_ROOT
        "${CMAKE_CURRENT_SOURCE_DIR}/.."
        ABSOLUTE)

else()

    set(WORKSPACE_ROOT "${CMAKE_SOURCE_DIR}")

endif()

set(SYSROOT_DIR "${WORKSPACE_ROOT}/sysroot")
set(SYSROOT_INCLUDE_DIR "${SYSROOT_DIR}/usr/include")
set(SYSROOT_LIB_DIR "${SYSROOT_DIR}/usr/lib")

set(CONFIG_DIR "${WORKSPACE_ROOT}/config")
set(THEME_CONFIG_SRC "${CONFIG_DIR}/themeConfig.json")

set(DEPLOY_ROOT_DIR "${WORKSPACE_ROOT}/deploy")
set(DEPLOY_QT_HMI_DIR "${DEPLOY_ROOT_DIR}/qt_hmi")
set(DEPLOY_QT_LIB_DIR "${DEPLOY_QT_HMI_DIR}/lib")
file(MAKE_DIRECTORY "${DEPLOY_QT_HMI_DIR}")
file(MAKE_DIRECTORY "${DEPLOY_QT_LIB_DIR}")
set(CMAKE_AUTORCC ON)

# ============================================================
# Qt Framework Resolution
# ============================================================

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Quick
    Qml
)

qt_standard_project_setup()

# ============================================================
# RCC Tool Resolution
# ============================================================

if(TARGET Qt6::rcc)

    get_target_property(
        RCC_TOOL
        Qt6::rcc
        LOCATION)

else()

    find_program(
        RCC_TOOL
        rcc
        HINTS "${Qt6_DIR}/../../../bin")

endif()

# ============================================================
# Platform Detection
# ============================================================

if(WIN32)

    add_compile_definitions(
        OS_WINDOWS
        WIN32_LEAN_AND_MEAN
        _CRT_SECURE_NO_WARNINGS)

    set(TARGET_PLATFORM "WINDOWS")
    set(PLATFORM_SYSTEM_LIBS ws2_32)

elseif(QNX OR CMAKE_SYSTEM_NAME STREQUAL "QNX")

    add_compile_definitions(
        OS_QNX
        __QNX__
        __QNXNTO__)

    set(TARGET_PLATFORM "QNX")
    set(PLATFORM_SYSTEM_LIBS slog2 socket m)

elseif(UNIX)

    add_compile_definitions(
        OS_LINUX
        _GNU_SOURCE)

    set(TARGET_PLATFORM "LINUX")
    set(PLATFORM_SYSTEM_LIBS pthread dl m)

else()

    message(FATAL_ERROR
        "Unsupported platform. Supported platforms are Windows, Linux and QNX")

endif()

# ============================================================
# Source Files
# ============================================================

set(CLUSTER_HMI_SOURCES

    src/main.cpp
    src/Application.h
    src/Application.cpp
    src/ResourceHandler.h
    src/ResourceHandler.cpp
    src/vehicleDataReader/VehicleDataReader.h
    src/vehicleDataReader/VehicleDataReader.cpp
    src/telltaleUiHandler/Telltale.cpp
    src/telltaleUiHandler/Telltale.h
    src/telltaleUiHandler/TelltaleUiHandler.h
    src/telltaleUiHandler/TelltaleUiHandler.cpp
    uiPresenters/main.qrc
)

# ============================================================
# Executable Target
# ============================================================

qt_add_executable(ClusterHMI
    ${CLUSTER_HMI_SOURCES}
    assets/defaultColor/defaultColorResources.qrc
    assets/common/commonResources.qrc
    uiPresenters/common/common.qrc

)

set_target_properties(ClusterHMI PROPERTIES
    OUTPUT_NAME "qt_hmi"
)

# ============================================================
# Include Directories
# ============================================================

target_include_directories(ClusterHMI

    PRIVATE

        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/uiPresenters
        ${CMAKE_CURRENT_SOURCE_DIR}/src/telltaleUiHandler

        ${SYSROOT_INCLUDE_DIR}
)

# ============================================================
# Link Directories
# ============================================================

target_link_directories(ClusterHMI

    PRIVATE

        ${DEPLOY_QT_LIB_DIR}
        ${SYSROOT_LIB_DIR}
)

# ============================================================
# Libraries
# ============================================================

target_link_libraries(ClusterHMI

    PRIVATE

        Qt6::Core
        Qt6::Gui
        Qt6::Quick
        Qt6::Qml

        logger
        themeManager
        vehicleDataManager
        vehicleDataInterfacePlugin
        resourceController
)

if(PLATFORM_SYSTEM_LIBS)

    target_link_libraries(
        ClusterHMI
        PRIVATE
        ${PLATFORM_SYSTEM_LIBS}
    )

endif()

# ============================================================
# Common Components
# ============================================================

add_subdirectory(uiPresenters/commonComponents)

add_dependencies(
    ClusterHMI
    commonComponents
)

# ============================================================
# Individual Theme Flags & Subdirectories
# ============================================================

option(THEME_DEFAULT_COLOR "Compile defaultColor Theme" ON)
option(THEME_DEFAULT_IMAGE "Compile defaultImage Theme" OFF)
option(THEME_CLASSIC       "Compile classic Theme"      OFF)

if(THEME_DEFAULT_COLOR)

    add_subdirectory(uiPresenters/defaultColor)
    add_subdirectory(assets/defaultColor)
    add_subdirectory(assets/common)
    add_subdirectory(uiPresenters/common)

    add_dependencies(ClusterHMI defaultColor)
    add_dependencies(ClusterHMI defaultColorResources)
    add_dependencies(ClusterHMI commonResources)
    add_dependencies(ClusterHMI common)

endif()

if(THEME_DEFAULT_IMAGE)

    add_subdirectory(assets/defaultImage)

    add_dependencies(
        ClusterHMI
        defaultImage
    )

endif()

if(THEME_CLASSIC)

    add_subdirectory(uiPresenters/classic)

    add_dependencies(
        ClusterHMI
        classic
    )

endif()

# ============================================================
# Deploy Executable & Main.qml
# ============================================================

add_custom_command(

    TARGET ClusterHMI

    POST_BUILD

    COMMAND ${CMAKE_COMMAND} -E make_directory
        "${DEPLOY_QT_HMI_DIR}"

    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:ClusterHMI>
        "${DEPLOY_QT_HMI_DIR}/$<TARGET_FILE_NAME:ClusterHMI>"

    COMMAND ${CMAKE_COMMAND} -E make_directory
        "${DEPLOY_QT_HMI_DIR}/uiPresenters"

    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/uiPresenters/Main.qml"
        "${DEPLOY_QT_HMI_DIR}/uiPresenters/Main.qml"

    COMMENT
        "Deploying qt_hmi executable and on-disk Main.qml"
)

# ============================================================
# Deploy Theme Configuration
# ============================================================

if(EXISTS "${THEME_CONFIG_SRC}")

    add_custom_command(

        TARGET ClusterHMI

        POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E copy_if_different

            "${THEME_CONFIG_SRC}"

            "${DEPLOY_QT_HMI_DIR}/themeConfig.json"

        COMMENT
            "Deploying themeConfig.json"
    )

endif()

# ============================================================
# Build Summary
# ============================================================

message(STATUS "")
message(STATUS "========================================")
message(STATUS "Qt HMI Build Summary")
message(STATUS "========================================")

message(STATUS "TARGET_PLATFORM          = ${TARGET_PLATFORM}")
message(STATUS "CMAKE_CXX_STANDARD       = ${CMAKE_CXX_STANDARD}")

message(STATUS "TARGET_OUTPUT_NAME       = qt_hmi")

message(STATUS "QML_ENTRY_FILE           = uiPresenters/Main.qml")

message(STATUS "RCC_TOOL                 = ${RCC_TOOL}")

message(STATUS "THEME_DEFAULT_COLOR      = ${THEME_DEFAULT_COLOR}")
message(STATUS "THEME_DEFAULT_IMAGE      = ${THEME_DEFAULT_IMAGE}")
message(STATUS "THEME_CLASSIC            = ${THEME_CLASSIC}")

message(STATUS "----------------------------------------")

message(STATUS "WORKSPACE_ROOT           = ${WORKSPACE_ROOT}")

message(STATUS "SYSROOT_DIR              = ${SYSROOT_DIR}")
message(STATUS "SYSROOT_INCLUDE_DIR      = ${SYSROOT_INCLUDE_DIR}")
message(STATUS "SYSROOT_LIB_DIR          = ${SYSROOT_LIB_DIR}")

message(STATUS "CONFIG_DIR               = ${CONFIG_DIR}")
message(STATUS "THEME_CONFIG_SRC         = ${THEME_CONFIG_SRC}")

message(STATUS "DEPLOY_ROOT_DIR          = ${DEPLOY_ROOT_DIR}")
message(STATUS "DEPLOY_QT_HMI_DIR        = ${DEPLOY_QT_HMI_DIR}")
message(STATUS "DEPLOY_QT_LIB_DIR        = ${DEPLOY_QT_LIB_DIR}")

message(STATUS "========================================")
message(STATUS "")