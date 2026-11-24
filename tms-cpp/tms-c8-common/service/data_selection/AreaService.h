#ifndef _AREA_SERVICE_H_
#define _AREA_SERVICE_H_

#include "stdafx.h"
#include "domain/query/data_selection/DataSelectionQueries.h"
#include "domain/vo/AreaJsonVO.h"

/*
 * 地区子级服务（独立新类，不改动组长已有的 DataSelectionService）
 * 只服务地区接口：/data-selection/area/query-all
 */
class AreaService
{
public:
    AreaJsonVO::Wrapper queryAreaChildren(const AreaQuery::Wrapper& query);
};

#endif
