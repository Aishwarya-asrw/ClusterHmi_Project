#pragma once

#include "VehicleDataTypes.h"

class IVehicleDataInterfacePlugin
{
public:

    virtual ~IVehicleDataInterfacePlugin() = default;

    virtual void vehicleGaugeDataCbk(const uint64_t gaugeId, int value, int offset ) = 0;

    virtual void vehicleTellTaleDataCbk(const uint64_t tellTaleId, int value) = 0;

    virtual void vehiclePowerDataCbk(const uint64_t powerState, int error) = 0;
};
