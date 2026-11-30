#include "stdafx.h"
#include "DriverService.h"
#include "dao/data_selection/DriverDAO.h"

DriverJsonVO::Wrapper DriverService::queryDriverPage(const DriverQuery::Wrapper& query, uint64_t enterpriseId)
{
    auto page = DriverPageVO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;

    DriverDAO dao;
    page->total = static_cast<v_int64>(dao.count(query, enterpriseId));
    page->calcPages();

    auto doList = dao.selectAll(query, enterpriseId);
    for (auto one : doList)
    {
        auto vo = DriverVO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(vo, one,
            driverId, DriverId,
            driverName, DriverName,
            telephone, Telephone);
        page->addData(vo);
    }

    auto result = DriverJsonVO::createShared();
    result->success(page);
    return result;
}
