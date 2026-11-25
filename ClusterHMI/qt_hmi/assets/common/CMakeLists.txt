cmake_minimum_required(VERSION 3.16)

project(commonResources NONE)

set(TARGET_NAME "commonResources")

set(QRC_FILE "${CMAKE_CURRENT_SOURCE_DIR}/commonResources.qrc")

set(OUTPUT_RCC "${CMAKE_CURRENT_BINARY_DIR}/commonResources.rcc")
set(DEPLOY_RCC "${DEPLOY_QT_HMI_DIR}/commonResources.rcc")

# Rebuild the rcc when any image changes (not only when the .qrc changes)
file(GLOB_RECURSE COMMON_IMAGES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/tellTalesimage/*")

add_custom_command(
    OUTPUT "${OUTPUT_RCC}"
    COMMAND "${RCC_TOOL}" --binary "${QRC_FILE}" -o "${OUTPUT_RCC}"
    DEPENDS "${QRC_FILE}" ${COMMON_IMAGES}
    COMMENT "Generating ${TARGET_NAME}.rcc"
    VERBATIM
)

add_custom_command(
    OUTPUT "${DEPLOY_RCC}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${OUTPUT_RCC}" "${DEPLOY_RCC}"
    DEPENDS "${OUTPUT_RCC}"
    COMMENT "Deploying ${TARGET_NAME}.rcc"
    VERBATIM
)

add_custom_target(${TARGET_NAME} ALL
    DEPENDS "${DEPLOY_RCC}"
)

message(STATUS "----------------------------------------")
message(STATUS "Target: ${TARGET_NAME}")
message(STATUS "RCC_TOOL   = ${RCC_TOOL}")
message(STATUS "QRC_FILE   = ${QRC_FILE}")
message(STATUS "OUTPUT_RCC = ${OUTPUT_RCC}")
message(STATUS "DEPLOY_RCC = ${DEPLOY_RCC}")
message(STATUS "----------------------------------------")