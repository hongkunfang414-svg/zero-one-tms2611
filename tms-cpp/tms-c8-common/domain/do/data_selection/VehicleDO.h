#ifndef _VEHICLE_DO_H_
#define _VEHICLE_DO_H_

#include "stdafx.h"
#include "BaseDO.h"

using namespace std;

class VehicleDO : public BaseDO
{
public:
    MYSQL_SYNTHESIZE(int64_t, vehicleId, VehicleId);
    MYSQL_SYNTHESIZE(string, vehicleNumber, VehicleNumber);
    MYSQL_SYNTHESIZE(string, enterpriseId, EnterpriseId);

    VehicleDO() : BaseDO("t_vehicle")
    {
        MYSQL_ADD_FIELD("vehicle_id", "ull", vehicleId);
        MYSQL_ADD_FIELD("vehicle_number", "s", vehicleNumber);
        MYSQL_ADD_FIELD("enterprise_id", "s", enterpriseId);
    }
};

typedef std::shared_ptr<VehicleDO> PtrVehicleDO;

#endif
