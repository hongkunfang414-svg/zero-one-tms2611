#ifndef _DRIVER_DO_H_
#define _DRIVER_DO_H_

#include "stdafx.h"
#include "BaseDO.h"

using namespace std;

class DriverDO : public BaseDO
{
public:
    MYSQL_SYNTHESIZE(int64_t, driverId, DriverId);
    MYSQL_SYNTHESIZE(string, driverName, DriverName);
    MYSQL_SYNTHESIZE(string, telephone, Telephone);
    MYSQL_SYNTHESIZE(string, enterpriseId, EnterpriseId);

    DriverDO() : BaseDO("t_driver")
    {
        MYSQL_ADD_FIELD("driver_id", "ull", driverId);
        MYSQL_ADD_FIELD("driver_name", "s", driverName);
        MYSQL_ADD_FIELD("telephone", "s", telephone);
        MYSQL_ADD_FIELD("enterprise_id", "s", enterpriseId);
    }
};

typedef std::shared_ptr<DriverDO> PtrDriverDO;

#endif
