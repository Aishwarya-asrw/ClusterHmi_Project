#ifndef VEHICLE_DATA_BASE_H
#define VEHICLE_DATA_BASE_H

#pragma once

#include "VehicleDataTypes.h"

class VehicleDatabase
{
public:

    static VehicleDatabase& instance();

    VehicleDatabase(const VehicleDatabase&) = delete;

    VehicleDatabase& operator=(const VehicleDatabase&) = delete;

    VehicleDatabase(VehicleDatabase&&) = delete;

    VehicleDatabase& operator=(VehicleDatabase&&) = delete;

public:

    void setGaugeData(const VehicleGaugeData& data);

    void setTellTaleData(const VehicleTellTaleData& data);

    void setPowerModeData(const VehiclePowerModeData& data);

    const VehiclePowerModeData& powerModeData() const;

    const VehicleGaugeData& gaugeData() const;

    const VehicleTellTaleData& tellTaleData() const;

private:

    VehicleDatabase() = default;

    ~VehicleDatabase() = default;

private:

    VehicleGaugeData m_gaugeData;

    VehicleTellTaleData m_tellTaleData;

    VehiclePowerModeData m_powerModeData;
};

#endif // VEHICLE_DATA_BASE_H
