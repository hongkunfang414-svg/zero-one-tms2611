#ifndef _SHIPPER_MAPPER_H_
#define _SHIPPER_MAPPER_H_

#include "stdafx.h"
#include "Mapper.h"
#include "domain/do/data_selection/ShipperDO.h"

class ShipperMapper : public Mapper<PtrShipperDO>
{
public:
    PtrShipperDO mapper(ResultSet* resultSet) const override
    {
        PtrShipperDO shipperDO = std::make_shared<ShipperDO>();
        shipperDO->setShipperId(resultSet->getInt64("shipper_id"));
        shipperDO->setConsignor(resultSet->getString("consignor"));
        shipperDO->setEnterpriseId(resultSet->getString("enterprise_id"));
        return shipperDO;
    }
};

#endif
