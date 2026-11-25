# set(TARGET_NAME "defaultColor")
# set(QRC_FILE "${CMAKE_CURRENT_SOURCE_DIR}/${TARGET_NAME}.qrc")
# set(OUTPUT_RCC "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.rcc")
# set(DEPLOY_RCC "${DEPLOY_QT_HMI_DIR}/${TARGET_NAME}.rcc")

# set(DEFAULT_COLOR_SOURCES
#     ${QRC_FILE}
#     "${CMAKE_CURRENT_SOURCE_DIR}/components/ProgressbarArcText.qml"
#     "${CMAKE_CURRENT_SOURCE_DIR}/components/ProgressbarImageText.qml"
# )

# add_custom_command(
#     OUTPUT "${OUTPUT_RCC}"
#     COMMAND ${RCC_TOOL} --binary "${QRC_FILE}" -o "${OUTPUT_RCC}"
#     DEPENDS ${DEFAULT_COLOR_SOURCES}
#     COMMENT "Compiling ${TARGET_NAME}.rcc from QML resources"
#     VERBATIM
# )

# add_custom_command(
#     OUTPUT "${DEPLOY_RCC}"
#     COMMAND ${CMAKE_COMMAND} -E copy_if_different "${OUTPUT_RCC}" "${DEPLOY_RCC}"
#     DEPENDS "${OUTPUT_RCC}"
#     COMMENT "Deploying ${TARGET_NAME}.rcc to ${DEPLOY_QT_HMI_DIR}"
#     VERBATIM
# )

# add_custom_target(${TARGET_NAME} ALL
#     DEPENDS "${DEPLOY_RCC}"
#     SOURCES ${DEFAULT_COLOR_SOURCES}
# )

# # ============================================================
# # Variable Summary
# # ============================================================
# message(STATUS "----------------------------------------")
# message(STATUS "Target: ${TARGET_NAME}")
# message(STATUS "TARGET_NAME             = ${TARGET_NAME}")
# message(STATUS "RCC_TOOL                = ${RCC_TOOL}")
# message(STATUS "QRC_FILE                = ${QRC_FILE}")
# message(STATUS "OUTPUT_RCC              = ${OUTPUT_RCC}")
# message(STATUS "DEPLOY_RCC              = ${DEPLOY_RCC}")
# message(STATUS "DEPLOY_QT_HMI_DIR       = ${DEPLOY_QT_HMI_DIR}")
# message(STATUS "----------------------------------------")


# with rcc
# cmake_minimum_required(VERSION 3.16)
# project(defaultColor NONE)

# set(TARGET_NAME "defaultColor")
# set(QRC_FILE "${CMAKE_CURRENT_SOURCE_DIR}/${TARGET_NAME}.qrc")
# set(OUTPUT_RCC "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.rcc")
# set(DEPLOY_RCC "${DEPLOY_QT_HMI_DIR}/${TARGET_NAME}.rcc")

# set(DEFAULT_COLOR_SOURCES
#     ${QRC_FILE}
#     "${CMAKE_CURRENT_SOURCE_DIR}/components/ProgressbarArcText.qml"
#     "${CMAKE_CURRENT_SOURCE_DIR}/components/ProgressbarImageText.qml"
# )

# # Ensure RCC_TOOL points to the valid Qt6 rcc executable target
# if(TARGET Qt6::rcc)
#     set(RCC_TOOL $<TARGET_FILE:Qt6::rcc>)
# else()
#     find_tool(RCC_TOOL rcc REQUIRED)
# endif()

# add_custom_command(
#     OUTPUT "${OUTPUT_RCC}"
#     COMMAND ${RCC_TOOL} --binary "${QRC_FILE}" -o "${OUTPUT_RCC}"
#     DEPENDS ${DEFAULT_COLOR_SOURCES}
#     COMMENT "Compiling ${TARGET_NAME}.rcc from QML resources"
#     VERBATIM
# )

# add_custom_command(
#     OUTPUT "${DEPLOY_RCC}"
#     COMMAND ${CMAKE_COMMAND} -E copy_if_different "${OUTPUT_RCC}" "${DEPLOY_RCC}"
#     DEPENDS "${OUTPUT_RCC}"
#     COMMENT "Deploying ${TARGET_NAME}.rcc to ${DEPLOY_QT_HMI_DIR}"
#     VERBATIM
# )

# add_custom_target(${TARGET_NAME} ALL
#     DEPENDS "${DEPLOY_RCC}"
#     SOURCES ${DEFAULT_COLOR_SOURCES}
# )

# # ============================================================
# # Variable Summary
# # ============================================================
# message(STATUS "----------------------------------------")
# message(STATUS "Target: ${TARGET_NAME}")
# message(STATUS "TARGET_NAME             = ${TARGET_NAME}")
# message(STATUS "RCC_TOOL                = ${RCC_TOOL}")
# message(STATUS "QRC_FILE                = ${QRC_FILE}")
# message(STATUS "OUTPUT_RCC              = ${OUTPUT_RCC}")
# message(STATUS "DEPLOY_RCC              = ${DEPLOY_RCC}")
# message(STATUS "DEPLOY_QT_HMI_DIR       = ${DEPLOY_QT_HMI_DIR}")
# message(STATUS "----------------------------------------")


# cmake_minimum_required(VERSION 3.16)

# project(defaultColor NONE)

# set(TARGET_NAME "defaultColor")

# set(QRC_FILE "${CMAKE_CURRENT_SOURCE_DIR}/defaultColor.qrc")
# set(OUTPUT_RCC "${CMAKE_CURRENT_BINARY_DIR}/defaultColor.rcc")
# set(DEPLOY_RCC "${DEPLOY_QT_HMI_DIR}/defaultColor.rcc")

# set(DEFAULT_COLOR_SOURCES
#     "${QRC_FILE}"
#     "${CMAKE_CURRENT_SOURCE_DIR}/components/ProgressbarArcText.qml"
#     "${CMAKE_CURRENT_SOURCE_DIR}/components/ProgressbarImageText.qml"
#     "${CMAKE_CURRENT_SOURCE_DIR}/OneDial.qml"
# )

# add_custom_command(
#     OUTPUT "${OUTPUT_RCC}"
#     COMMAND "${RCC_TOOL}" --binary "${QRC_FILE}" -o "${OUTPUT_RCC}"
#     DEPENDS ${DEFAULT_COLOR_SOURCES}
#     COMMENT "Generating defaultColor.rcc"
#     VERBATIM
# )

# add_custom_command(
#     OUTPUT "${DEPLOY_RCC}"
#     COMMAND ${CMAKE_COMMAND} -E copy_if_different
#             "${OUTPUT_RCC}" "${DEPLOY_RCC}"
#     DEPENDS "${OUTPUT_RCC}"
#     COMMENT "Deploying defaultColor.rcc"
#     VERBATIM
# )

# add_custom_target(defaultColor ALL
#     DEPENDS "${DEPLOY_RCC}"
# )
# message(STATUS "----------------------------------------")
# message(STATUS "Target: ${TARGET_NAME}")
# message(STATUS "TARGET_NAME             = ${TARGET_NAME}")
# message(STATUS "RCC_TOOL                = ${RCC_TOOL}")
# message(STATUS "QRC_FILE                = ${QRC_FILE}")
# message(STATUS "OUTPUT_RCC              = ${OUTPUT_RCC}")
# message(STATUS "DEPLOY_RCC              = ${DEPLOY_RCC}")
# message(STATUS "DEPLOY_QT_HMI_DIR       = ${DEPLOY_QT_HMI_DIR}")
# message(STATUS "----------------------------------------")


cmake_minimum_required(VERSION 3.16)

project(defaultColor NONE)

set(TARGET_NAME "defaultColor")

set(QRC_FILE "${CMAKE_CURRENT_SOURCE_DIR}/defaultColor.qrc")

set(OUTPUT_RCC
    "${CMAKE_CURRENT_BINARY_DIR}/defaultColor.rcc"
)

set(DEPLOY_RCC
    "${DEPLOY_QT_HMI_DIR}/defaultColor.rcc"
)

# QML files included in defaultColor
set(DEFAULT_COLOR_SOURCES
    "${QRC_FILE}"

    "${CMAKE_CURRENT_SOURCE_DIR}/DefaultColor.qml"
    "${CMAKE_CURRENT_SOURCE_DIR}/OneDial.qml"
    "${CMAKE_CURRENT_SOURCE_DIR}/TwoDial.qml"
    "${CMAKE_CURRENT_SOURCE_DIR}/Digital.qml"
    "${CMAKE_CURRENT_SOURCE_DIR}/TwoDialImages.qml"

    "${CMAKE_CURRENT_SOURCE_DIR}/components/ProgressbarArcText.qml"
    "${CMAKE_CURRENT_SOURCE_DIR}/components/ProgressbarImageText.qml"
    "${CMAKE_CURRENT_SOURCE_DIR}/components/ProgressbarHorizontal.qml"
    "${CMAKE_CURRENT_SOURCE_DIR}/components/ProgressbarImageHorizontal.qml"
    "${CMAKE_CURRENT_SOURCE_DIR}/components/ProgressbarHorizantalText.qml"
    "${CMAKE_CURRENT_SOURCE_DIR}/components/ProgressbarImageHorizontalText.qml"
)

# Generate RCC
add_custom_command(
    OUTPUT "${OUTPUT_RCC}"
    COMMAND "${RCC_TOOL}" --binary "${QRC_FILE}" -o "${OUTPUT_RCC}"
    DEPENDS ${DEFAULT_COLOR_SOURCES}
    COMMENT "Generating defaultColor.rcc"
    VERBATIM
)

# Deploy RCC
add_custom_command(
    OUTPUT "${DEPLOY_RCC}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${OUTPUT_RCC}" "${DEPLOY_RCC}"
    DEPENDS "${OUTPUT_RCC}"
    COMMENT "Deploying defaultColor.rcc"
    VERBATIM
)

# RCC build target
add_custom_target(defaultColor ALL
    DEPENDS "${DEPLOY_RCC}"
)

# Display QML files in Qt Creator project tree
add_custom_target(defaultColorQmlFiles SOURCES
    ${DEFAULT_COLOR_SOURCES}
)

message(STATUS "----------------------------------------")
message(STATUS "Target: ${TARGET_NAME}")
message(STATUS "RCC_TOOL = ${RCC_TOOL}")
message(STATUS "QRC_FILE = ${QRC_FILE}")
message(STATUS "OUTPUT_RCC = ${OUTPUT_RCC}")
message(STATUS "DEPLOY_RCC = ${DEPLOY_RCC}")
message(STATUS "----------------------------------------")
