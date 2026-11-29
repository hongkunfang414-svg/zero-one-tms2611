#include "stdafx.h"
#include "ShipperService.h"
#include "dao/data_selection/ShipperDAO.h"

ShipperJsonVO::Wrapper ShipperService::queryShipperPage(const ShipperQuery::Wrapper& query, uint64_t enterpriseId)
{
    auto page = ShipperPageVO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;

    ShipperDAO dao;
    page->total = static_cast<v_int64>(dao.count(query, enterpriseId));
    page->calcPages();

    auto doList = dao.selectAll(query, enterpriseId);
    for (auto one : doList)
    {
        auto vo = ShipperVO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(vo, one,
            shipperId, ShipperId,
            consignor, Consignor);
        page->addData(vo);
    }

    auto result = ShipperJsonVO::createShared();
    result->success(page);
    return result;
}
