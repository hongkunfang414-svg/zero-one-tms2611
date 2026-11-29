#ifndef _SHIPPER_DO_H_
#define _SHIPPER_DO_H_

#include "stdafx.h"
#include "BaseDO.h"

using namespace std;

class ShipperDO : public BaseDO
{
public:
    MYSQL_SYNTHESIZE(int64_t, shipperId, ShipperId);
    MYSQL_SYNTHESIZE(string, consignor, Consignor);
    MYSQL_SYNTHESIZE(string, enterpriseId, EnterpriseId);

    ShipperDO() : BaseDO("t_shipper")
    {
        MYSQL_ADD_FIELD("shipper_id", "ull", shipperId);
        MYSQL_ADD_FIELD("consignor", "s", consignor);
        MYSQL_ADD_FIELD("enterprise_id", "s", enterpriseId);
    }
};

typedef std::shared_ptr<ShipperDO> PtrShipperDO;

#endif
