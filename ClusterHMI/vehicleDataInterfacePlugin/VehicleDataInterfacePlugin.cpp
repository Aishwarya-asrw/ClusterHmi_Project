#include "VehicleDataInterfacePlugin.h"
#include <IVehicleDataInterfacePlugin.h>
#include "../logger/Logger.h"

#ifdef BUILD_DIAGNOSTICS

#include <chrono>

#endif

VehicleDataInterfacePlugin&
VehicleDataInterfacePlugin::instance()
{
    static VehicleDataInterfacePlugin provider;

    return provider;
}

bool VehicleDataInterfacePlugin::initialize(IVehicleDataInterfacePlugin* interfacePtr,
    const std::string& hmiType)
{
    LOG_INFO("VehicleDataInterfacePlugin:: INITIALIZE hmi=",hmiType , "interfacePtr=", interfacePtr);
    if (interfacePtr == nullptr)
    {
        LOG_INFO("VehicleDataInterfacePlugin:: INITIALIZE interfacePtr is null");
        return false;
    }

    m_interface = interfacePtr;
    m_hmiType = hmiType;
    m_icount = 0;

#ifdef BUILD_DIAGNOSTICS

    startDiagnostics();

#endif

    return true;
}

void VehicleDataInterfacePlugin::deinitialize()
{
#ifdef BUILD_DIAGNOSTICS

    stopDiagnostics();

#endif

    m_interface = nullptr;

    m_hmiType.clear();
}

const std::string&
VehicleDataInterfacePlugin::hmiType() const
{
    return m_hmiType;
}

#ifdef BUILD_DIAGNOSTICS

void VehicleDataInterfacePlugin::startDiagnostics()
{
    if (m_running)
    {
        return;
    }
LOG_INFO("VehicleDataInterfacePlugin:: startDiagnostics");
    m_running = true;

    m_diagnosticsThread =
        std::thread(
            &VehicleDataInterfacePlugin::diagnosticsThread,
            this);
}

void VehicleDataInterfacePlugin::stopDiagnostics()
{
    m_running = false;

    if (m_diagnosticsThread.joinable())
    {
        m_diagnosticsThread.join();
    }
}

void VehicleDataInterfacePlugin::diagnosticsThread()
{
    LOG_INFO("VehicleDataInterfacePlugin:: diagnosticsThread");

    float speed = 0.0F;

    while (m_running)
    {
        speed += 5.0F;

        if (speed > 240.0F)
        {
            speed = 0.0F;
        }

        //gaugeData.speed = speed;
        gaugeData.speed = static_cast<uint32_t>(speed);

        // gaugeData.rpm =
        //     800.0F + (speed * 20.0F);
        gaugeData.rpm =
            static_cast<uint32_t>(800.0F + (speed * 20.0F));

        //gaugeData.fuelLevel = 75.0F;
        gaugeData.fuelLevel=static_cast<uint32_t>(75.0F);
        tellTaleData.seatBeltWarning =
            (static_cast<int>(speed) % 20) < 10;

        tellTaleData.batteryWarning = !tellTaleData.batteryWarning;

        tellTaleData.engineWarning = !tellTaleData.engineWarning;

        tellTaleData.doorFROpenWarning = !tellTaleData.doorFROpenWarning;
        tellTaleData.doorFLOpenWarning = !tellTaleData.doorFLOpenWarning;
        tellTaleData.doorRLOpenWarning = !tellTaleData.doorRLOpenWarning;
        tellTaleData.doorRROpenWarning = !tellTaleData.doorRROpenWarning;
        tellTaleData.doorTGOpenWarning = !tellTaleData.doorTGOpenWarning;
        tellTaleData.doorHoodOpenWarning = !tellTaleData.doorHoodOpenWarning;

        if (m_interface != nullptr)
        {
            m_interface->vehicleGaugeDataCbk(
                1U,             // Speed Gauge
                static_cast<int>(gaugeData.speed),
                0);

            m_interface->vehicleGaugeDataCbk(
                2U,             // RPM Gauge
                static_cast<int>(gaugeData.rpm),
                0);

            m_interface->vehicleTellTaleDataCbk(
                101U,           // Seatbelt TT
                tellTaleData.engineWarning);

            m_interface->vehicleTellTaleDataCbk(
                102U,           // Battery TT
                tellTaleData.batteryWarning);

            m_interface->vehicleTellTaleDataCbk(
                103U,           // Battery TT
                tellTaleData.doorFROpenWarning);

            if(m_icount == 2){

            m_interface->vehicleTellTaleDataCbk(
                104U,           // Battery TT
                tellTaleData.doorFLOpenWarning);

            m_interface->vehicleTellTaleDataCbk(
                105U,           // Battery TT
                tellTaleData.doorRLOpenWarning);
                m_icount = 0;
            }
            m_icount = m_icount+1;


            m_interface->vehicleTellTaleDataCbk(
                106U,           // Battery TT
                tellTaleData.doorRROpenWarning);

            m_interface->vehicleTellTaleDataCbk(
                107U,           // Battery TT
                tellTaleData.doorTGOpenWarning);

            m_interface->vehicleTellTaleDataCbk(
                108U,           // Battery TT
                tellTaleData.doorHoodOpenWarning);
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(100));
    }
}

#endif