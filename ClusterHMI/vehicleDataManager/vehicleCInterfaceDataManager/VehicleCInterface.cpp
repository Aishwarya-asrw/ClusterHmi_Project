#include "VehicleCInterface.h"
#include "VehicleDatabase.h"
#include "VehicleDataManager.h"

#include <memory>
#include <mutex>

namespace {
// Manages the lifetime of VehicleDataManager without modifying any existing classes.
static VehicleDataManager* s_dataManager = nullptr;
static std::mutex s_lifecycleMutex;
}

extern "C" {

BRIDGE_API void VehicleCInterface_Init(void)
{
    std::lock_guard<std::mutex> lock(s_lifecycleMutex);
    if (!s_dataManager) {
        // Calling constructor executes:
        // VehicleDataProvider::instance().initialize(this, "HMI");
        s_dataManager = new VehicleDataManager();
    }
}

BRIDGE_API bool VehicleCInterface_IsInitialized(void)
{
    std::lock_guard<std::mutex> lock(s_lifecycleMutex);
    return (s_dataManager != nullptr);
}

BRIDGE_API void VehicleCInterface_Shutdown(void)
{
    std::lock_guard<std::mutex> lock(s_lifecycleMutex);
    if (s_dataManager) {
        // Destroying s_dataManager triggers ~VehicleDataManager(), which executes:
        // VehicleDataProvider::instance().deinitialize();
        s_dataManager= nullptr;
        delete s_dataManager;


    }
}

BRIDGE_API bool VehicleCInterface_GetGaugeData(VehicleGaugeData* outData)
{
    if (!outData) {
        return false;
    }

    *outData = VehicleDatabase::instance().gaugeData();
    return true;
}

bool VehicleCInterface_GetPowerData(VehiclePowerModeData *outData)
{
    if (!outData) {
        return false;
    }

    *outData = VehicleDatabase::instance().powerModeData();
    return true;
}

BRIDGE_API bool VehicleCInterface_GetTellTaleData(VehicleTellTaleData* outData)
{
    if (!outData) {
        return false;
    }

    *outData = VehicleDatabase::instance().tellTaleData();
    return true;
}

BRIDGE_API void VehicleCInterface_SetGaugeData(const VehicleGaugeData* data)
{
    if (data) {
        VehicleDatabase::instance().setGaugeData(*data);
    }
}

BRIDGE_API void VehicleCInterface_SetTellTaleData(const VehicleTellTaleData* data)
{
    if (data) {
        VehicleDatabase::instance().setTellTaleData(*data);
    }
}

} // extern "C"

