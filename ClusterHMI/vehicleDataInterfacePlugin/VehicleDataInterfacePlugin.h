#pragma once

#include <string>

#ifdef BUILD_DIAGNOSTICS

#include <atomic>
#include <thread>
#include <VehicleDataTypes.h>

#endif

class IVehicleDataInterfacePlugin;

class VehicleDataInterfacePlugin
{
public:

    static VehicleDataInterfacePlugin& instance();

    VehicleDataInterfacePlugin(
        const VehicleDataInterfacePlugin&) = delete;

    VehicleDataInterfacePlugin& operator=(
        const VehicleDataInterfacePlugin&) = delete;

public:

    bool initialize(
        IVehicleDataInterfacePlugin* interfacePtr,
        const std::string& hmiType);

    void deinitialize();

    const std::string&
    hmiType() const;

private:

#ifdef BUILD_DIAGNOSTICS

    void startDiagnostics();

    void stopDiagnostics();

    void diagnosticsThread();

#endif

private:

    VehicleDataInterfacePlugin() = default;

    ~VehicleDataInterfacePlugin() = default;

private:

    IVehicleDataInterfacePlugin*
        m_interface{nullptr};

    std::string m_hmiType;

#ifdef BUILD_DIAGNOSTICS

    std::thread m_diagnosticsThread;

    std::atomic_bool m_running{false};
    VehicleGaugeData gaugeData;

    VehicleTellTaleData tellTaleData;
    int m_icount;

#endif
};
