#pragma once

#include <stdbool.h>
#include "VehicleDataTypes.h"

// Symbol visibility / dynamic library export macros
#if defined(_WIN32) || defined(_WIN64)
#ifdef VEHICLE_BRIDGE_EXPORTS
#define BRIDGE_API __declspec(dllexport)
#else
#define BRIDGE_API __declspec(dllimport)
#endif
#else
#define BRIDGE_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes the vehicle data subsystem.
 * Instantiates VehicleDataManager, which automatically triggers
 * VehicleDataProvider::instance().initialize(this, "HMI").
 */
BRIDGE_API void VehicleCInterface_Init(void);

/**
 * @brief Checks if the subsystem is currently initialized and running.
 * @return true if initialized, false otherwise.
 */
BRIDGE_API bool VehicleCInterface_IsInitialized(void);

/**
 * @brief Shuts down the subsystem.
 * Destroys VehicleDataManager, triggering VehicleDataProvider::instance().deinitialize().
 */
BRIDGE_API void VehicleCInterface_Shutdown(void);

/**
 * @brief Reads the current snapshot of gauge data from the database.
 * @param outData Pointer to caller-allocated VehicleGaugeData buffer.
 * @return true if successfully copied, false if outData is NULL.
 */
BRIDGE_API bool VehicleCInterface_GetGaugeData(VehicleGaugeData* outData);

/**
 * @brief Reads the current snapshot of tell-tale data from the database.
 * @param outData Pointer to caller-allocated VehicleTellTaleData buffer.
 * @return true if successfully copied, false if outData is NULL.
 */
BRIDGE_API bool VehicleCInterface_GetPowerData(VehiclePowerModeData* outData);

/**
 * @brief Reads the current snapshot of tell-tale data from the database.
 * @param outData Pointer to caller-allocated VehicleTellTaleData buffer.
 * @return true if successfully copied, false if outData is NULL.
 */
BRIDGE_API bool VehicleCInterface_GetTellTaleData(VehicleTellTaleData* outData);

/**
 * @brief Updates/injects gauge data into the core database.
 * @param data Pointer to the VehicleGaugeData containing new values.
 */
BRIDGE_API void VehicleCInterface_SetGaugeData(const VehicleGaugeData* data);

/**
 * @brief Updates/injects tell-tale data into the core database.
 * @param data Pointer to the VehicleTellTaleData containing new values.
 */
BRIDGE_API void VehicleCInterface_SetTellTaleData(const VehicleTellTaleData* data);

#ifdef __cplusplus
}
#endif