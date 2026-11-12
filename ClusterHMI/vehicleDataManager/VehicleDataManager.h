#include "IVehicleDataInterfacePlugin.h"

class VehicleDataManager : public IVehicleDataInterfacePlugin
{
public:
    VehicleDataManager ();
    virtual ~VehicleDataManager();

    void initVehicleDataProvider();

    virtual void vehicleGaugeDataCbk(const uint64_t gaugeId, int value, int offset ) override;

    virtual void vehicleTellTaleDataCbk(const uint64_t tellTaleId, int value) override;

    virtual void vehiclePowerDataCbk(const uint64_t powerState, int error) override;
};