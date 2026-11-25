
cmake_minimum_required(VERSION 3.16)

project(defaultColorResources NONE)

set(TARGET_NAME "defaultColorResources")

set(QRC_FILE "${CMAKE_CURRENT_SOURCE_DIR}/defaultColorResources.qrc")

set(OUTPUT_RCC
    "${CMAKE_CURRENT_BINARY_DIR}/defaultColorResources.rcc"
)

set(DEPLOY_RCC
    "${DEPLOY_QT_HMI_DIR}/defaultColorResources.rcc"
)

add_custom_command(
    OUTPUT "${OUTPUT_RCC}"
    COMMAND "${RCC_TOOL}" --binary "${QRC_FILE}" -o "${OUTPUT_RCC}"
    DEPENDS "${QRC_FILE}"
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
message(STATUS "RCC_TOOL       = ${RCC_TOOL}")
message(STATUS "QRC_FILE       = ${QRC_FILE}")
message(STATUS "OUTPUT_RCC     = ${OUTPUT_RCC}")
message(STATUS "DEPLOY_RCC     = ${DEPLOY_RCC}")
message(STATUS "----------------------------------------")
