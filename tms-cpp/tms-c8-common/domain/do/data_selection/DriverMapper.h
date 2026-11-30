#ifndef _DRIVER_MAPPER_H_
#define _DRIVER_MAPPER_H_

#include "stdafx.h"
#include "Mapper.h"
#include "domain/do/data_selection/DriverDO.h"

class DriverMapper : public Mapper<PtrDriverDO>
{
public:
    PtrDriverDO mapper(ResultSet* resultSet) const override
    {
        PtrDriverDO driverDO = std::make_shared<DriverDO>();
        driverDO->setDriverId(resultSet->getInt64("driver_id"));
        driverDO->setDriverName(resultSet->getString("driver_name"));
        driverDO->setTelephone(resultSet->getString("telephone"));
        driverDO->setEnterpriseId(resultSet->getString("enterprise_id"));
        return driverDO;
    }
};

#endif
