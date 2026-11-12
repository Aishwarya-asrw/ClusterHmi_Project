#include "VehicleDataManager.h"
#include "VehicleDataInterfacePlugin.h"
#include "../logger/Logger.h"
#include <iostream>
#include <string>
#include "VehicleDatabase.h"

VehicleDataManager::VehicleDataManager()
{
    LOG_INFO("VehicleDataManager::VehicleDataManager");
    VehicleDataInterfacePlugin::instance().initialize(this,"HMI");
}

void VehicleDataManager::vehicleGaugeDataCbk(const uint64_t gaugeId, int value, int offset)
{
    //LOG_INFO("VehicleDataInterfacePlugin::vehicleGaugeDataCbk gaugeId=",gaugeId,"value",value);
    VehicleGaugeData tempGaugeData = VehicleDatabase::instance().gaugeData();
    if(gaugeId == 1)
    {
        tempGaugeData.speed = value;
    }
    else if(gaugeId == 2)
    {
        tempGaugeData.rpm = value;
    }
    VehicleDatabase::instance().setGaugeData(tempGaugeData);
}

void VehicleDataManager::vehicleTellTaleDataCbk(const uint64_t tellTaleId, int value)
{
    //LOG_INFO("VehicleDataProvider::vehicleTellTaleDataCbk gaugeId=",tellTaleId,"value",value);
    VehicleTellTaleData tempTellTaleData = VehicleDatabase::instance().tellTaleData();
    if(tellTaleId == 101)
    {
        tempTellTaleData.batteryWarning = value;
    }
    else if(tellTaleId == 102)
    {
        tempTellTaleData.engineWarning = value;
    }
    else if(tellTaleId == 103)
    {
        tempTellTaleData.doorFROpenWarning = value;
    }
    else if(tellTaleId == 104)
    {
        tempTellTaleData.doorFLOpenWarning = value;
    }
    else if(tellTaleId == 105)
    {
        tempTellTaleData.doorRLOpenWarning = value;
    }
    else if(tellTaleId == 106)
    {
        tempTellTaleData.doorRROpenWarning = value;
    }
    else if(tellTaleId == 107)
    {
        tempTellTaleData.doorTGOpenWarning = value;
    }
    else if(tellTaleId == 108)
    {
        tempTellTaleData.doorHoodOpenWarning = value;
    }
    VehicleDatabase::instance().setTellTaleData(tempTellTaleData);
}

void VehicleDataManager::vehiclePowerDataCbk(const uint64_t powerState, int error)
{
    LOG_INFO("VehicleDataManager::vehiclePowerDataCbk = ",powerState);
}

VehicleDataManager::~VehicleDataManager()
{
    VehicleDataInterfacePlugin::instance().deinitialize();
}

void VehicleDataManager::initVehicleDataProvider()
{
    LOG_INFO("VehicleDataManager::initVehicleDataProvider");
    VehicleDataInterfacePlugin::instance().initialize(this,"HMI");
}
