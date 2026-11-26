#include "stdafx.h"
#include "VehicleService.h"
#include "dao/data_selection/VehicleDAO.h"

VehicleJsonVO::Wrapper VehicleService::queryVehiclePage(const VehicleQuery::Wrapper& query, uint64_t enterpriseId)
{
    auto page = VehiclePageVO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;

    VehicleDAO dao;
    page->total = static_cast<v_int64>(dao.count(query, enterpriseId));
    page->calcPages();

    auto doList = dao.selectAll(query, enterpriseId);
    for (auto one : doList)
    {
        auto vo = VehicleVO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(vo, one,
            vehicleId, VehicleId,
            vehicleNumber, VehicleNumber);
        page->addData(vo);
    }

    auto result = VehicleJsonVO::createShared();
    result->success(page);
    return result;
}
