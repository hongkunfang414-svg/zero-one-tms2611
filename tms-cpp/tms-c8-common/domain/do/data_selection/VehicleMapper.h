#ifndef _VEHICLE_MAPPER_H_
#define _VEHICLE_MAPPER_H_

#include "stdafx.h"
#include "Mapper.h"
#include "domain/do/data_selection/VehicleDO.h"

class VehicleMapper : public Mapper<PtrVehicleDO>
{
public:
    PtrVehicleDO mapper(ResultSet* resultSet) const override
    {
        PtrVehicleDO vehicleDO = std::make_shared<VehicleDO>();
        vehicleDO->setVehicleId(resultSet->getInt64("vehicle_id"));
        vehicleDO->setVehicleNumber(resultSet->getString("vehicle_number"));
        vehicleDO->setEnterpriseId(resultSet->getString("enterprise_id"));
        return vehicleDO;
    }
};

#endif
