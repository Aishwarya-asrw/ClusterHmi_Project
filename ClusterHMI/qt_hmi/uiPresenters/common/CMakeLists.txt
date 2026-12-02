set(TARGET_NAME "common")
set(QRC_FILE   "${CMAKE_CURRENT_SOURCE_DIR}/${TARGET_NAME}.qrc")
set(OUTPUT_RCC "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}.rcc")
set(DEPLOY_RCC "${DEPLOY_QT_HMI_DIR}/${TARGET_NAME}.rcc")

# Rebuild the rcc when a QML file changes, not only when the .qrc changes
file(GLOB COMMON_QML CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.qml")

set(COMMON_SOURCES
    ${QRC_FILE}
    ${COMMON_QML}
)

add_custom_command(
    OUTPUT "${OUTPUT_RCC}"
    COMMAND ${RCC_TOOL} --binary "${QRC_FILE}" -o "${OUTPUT_RCC}"
    DEPENDS ${COMMON_SOURCES}
    COMMENT "Compiling ${TARGET_NAME}.rcc"
    VERBATIM
)

add_custom_command(
    OUTPUT "${DEPLOY_RCC}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${OUTPUT_RCC}" "${DEPLOY_RCC}"
    DEPENDS "${OUTPUT_RCC}"
    COMMENT "Deploying ${TARGET_NAME}.rcc to ${DEPLOY_QT_HMI_DIR}"
    VERBATIM
)

add_custom_target(${TARGET_NAME} ALL
    DEPENDS "${DEPLOY_RCC}"
    SOURCES ${COMMON_SOURCES}
)

# ============================================================
# Variable Summary
# ============================================================
message(STATUS "----------------------------------------")
message(STATUS "Target: ${TARGET_NAME}")
message(STATUS "RCC_TOOL                = ${RCC_TOOL}")
message(STATUS "QRC_FILE                = ${QRC_FILE}")
message(STATUS "OUTPUT_RCC              = ${OUTPUT_RCC}")
message(STATUS "DEPLOY_RCC              = ${DEPLOY_RCC}")
message(STATUS "DEPLOY_QT_HMI_DIR       = ${DEPLOY_QT_HMI_DIR}")
message(STATUS "----------------------------------------")