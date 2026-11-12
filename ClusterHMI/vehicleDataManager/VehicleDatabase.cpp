#include "VehicleDatabase.h"

VehicleDatabase& VehicleDatabase::instance()
{
    static VehicleDatabase database;

    return database;
}

void VehicleDatabase::setGaugeData(const VehicleGaugeData& data)
{
    m_gaugeData = data;
}

void VehicleDatabase::setTellTaleData(const VehicleTellTaleData& data)
{
    m_tellTaleData = data;
}

void VehicleDatabase::setPowerModeData(const VehiclePowerModeData &data)
{
    m_powerModeData = data;
}

const VehiclePowerModeData &VehicleDatabase::powerModeData() const
{
    return m_powerModeData;
}

const VehicleGaugeData& VehicleDatabase::gaugeData() const
{
    return m_gaugeData;
}

const VehicleTellTaleData& VehicleDatabase::tellTaleData() const
{
    return m_tellTaleData;
}