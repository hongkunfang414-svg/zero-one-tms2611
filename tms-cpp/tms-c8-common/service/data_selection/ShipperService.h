#ifndef _SHIPPER_SERVICE_H_
#define _SHIPPER_SERVICE_H_

#include "stdafx.h"
#include "domain/query/data_selection/DataSelectionQueries.h"
#include "domain/vo/ShipperJsonVO.h"

/*
 * 货主名称列表服务（独立新类，不改动组长已有的 DataSelectionService）
 * 只服务货主接口：/data-selection/shipper/query-all
 * enterpriseId 由 controller 从 token payload 取出后传入
 */
class ShipperService
{
public:
    ShipperJsonVO::Wrapper queryShipperPage(const ShipperQuery::Wrapper& query, uint64_t enterpriseId);
};

#endif
