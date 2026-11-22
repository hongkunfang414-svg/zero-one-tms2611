#ifndef _DS_CONTROLLER_H_
#define _DS_CONTROLLER_H_

#include "stdafx.h"
#include "ApiHelper.h"

using namespace oatpp;

// Query DTOs live in a separate header (oatpp requires DTO and ApiController
// codegen regions to be in different files).
#include "domain/dto/data_selection_04/DataSelectionQueries.h"

// VO response models (each JsonVO header includes its VO / PageVO)
#include "domain/vo/AreaJsonVO.h"
#include "domain/vo/ShipperJsonVO.h"
#include "domain/vo/DriverJsonVO.h"
#include "domain/vo/VehicleJsonVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

class DataSelectionController : public oatpp::web::server::api::ApiController {
public:
    API_ACCESS_DECLARE(DataSelectionController)

public:
    // exec implementations are inlined here so no separate .cpp is required
    // (stub data; Service phase will replace the bodies).
    AreaJsonVO::Wrapper execQueryAreaChildren(const AreaQuery::Wrapper& query) {
        auto vo = AreaJsonVO::createShared();
        auto list = oatpp::List<oatpp::Object<AreaVO>>::createShared();
        list->push_back(AreaVO::createShared());
        vo->data = list;
        return vo;
    }
    ShipperJsonVO::Wrapper execQueryShipperPage(const ShipperQuery::Wrapper& query) {
        auto page = ShipperPageVO::createShared();
        page->pageIndex = query->pageIndex;
        page->pageSize = query->pageSize;
        page->addData(ShipperVO::createShared());
        page->total = 1;
        page->calcPages();
        auto vo = ShipperJsonVO::createShared();
        vo->data = page;
        return vo;
    }
    DriverJsonVO::Wrapper execQueryDriverPage(const DriverQuery::Wrapper& query) {
        auto page = DriverPageVO::createShared();
        page->pageIndex = query->pageIndex;
        page->pageSize = query->pageSize;
        page->addData(DriverVO::createShared());
        page->total = 1;
        page->calcPages();
        auto vo = DriverJsonVO::createShared();
        vo->data = page;
        return vo;
    }
    VehicleJsonVO::Wrapper execQueryVehiclePage(const VehicleQuery::Wrapper& query) {
        auto page = VehiclePageVO::createShared();
        page->pageIndex = query->pageIndex;
        page->pageSize = query->pageSize;
        page->addData(VehicleVO::createShared());
        page->total = 1;
        page->calcPages();
        auto vo = VehicleJsonVO::createShared();
        vo->data = page;
        return vo;
    }

public:
    // 1) area children by parent code (no paging)
    ENDPOINT_INFO(queryAreaChildren) {
        API_DEF_ADD_COMMON_AUTH("Get child areas by parent code", AreaJsonVO::Wrapper, "DataSelection");
        API_DEF_ADD_QUERY_PARAMS(String, "parentCode", "Parent area code (0=root)", "0", false);
        API_DEF_ADD_QUERY_PARAMS(String, "areaName", "Area name (fuzzy)", "", false);
    }
    ENDPOINT(API_M_GET, "/area/queryAll", queryAreaChildren,
        QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
        API_HANDLER_QUERY_PARAM(query, AreaQuery, queryParams);
        return createDtoResponse(Status::CODE_200, execQueryAreaChildren(query));
    }

    // 2) shipper name list (condition + paging)
    ENDPOINT_INFO(queryShipperPage) {
        API_DEF_ADD_COMMON_AUTH("Get shipper name list", ShipperJsonVO::Wrapper, "DataSelection");
        API_DEF_ADD_QUERY_PARAMS(String, "consignor", "Shipper name (fuzzy)", "", false);
        API_DEF_ADD_QUERY_PARAMS(UInt64, "pageIndex", "Page index", 1, false);
        API_DEF_ADD_QUERY_PARAMS(UInt64, "pageSize", "Page size", 10, false);
    }
    ENDPOINT(API_M_GET, "/shipper/queryPage", queryShipperPage,
        QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
        API_HANDLER_QUERY_PARAM(query, ShipperQuery, queryParams);
        return createDtoResponse(Status::CODE_200, execQueryShipperPage(query));
    }

    // 3) driver name list (condition + paging)
    ENDPOINT_INFO(queryDriverPage) {
        API_DEF_ADD_COMMON_AUTH("Get driver name list", DriverJsonVO::Wrapper, "DataSelection");
        API_DEF_ADD_QUERY_PARAMS(String, "driverName", "Driver name (fuzzy)", "", false);
        API_DEF_ADD_QUERY_PARAMS(UInt64, "pageIndex", "Page index", 1, false);
        API_DEF_ADD_QUERY_PARAMS(UInt64, "pageSize", "Page size", 10, false);
    }
    ENDPOINT(API_M_GET, "/driver/queryPage", queryDriverPage,
        QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
        API_HANDLER_QUERY_PARAM(query, DriverQuery, queryParams);
        return createDtoResponse(Status::CODE_200, execQueryDriverPage(query));
    }

    // 4) vehicle name list (condition + paging)
    ENDPOINT_INFO(queryVehiclePage) {
        API_DEF_ADD_COMMON_AUTH("Get vehicle name list", VehicleJsonVO::Wrapper, "DataSelection");
        API_DEF_ADD_QUERY_PARAMS(String, "vehicleNumber", "Vehicle number (fuzzy)", "", false);
        API_DEF_ADD_QUERY_PARAMS(UInt64, "pageIndex", "Page index", 1, false);
        API_DEF_ADD_QUERY_PARAMS(UInt64, "pageSize", "Page size", 10, false);
    }
    ENDPOINT(API_M_GET, "/vehicle/queryPage", queryVehiclePage,
        QUERIES(QueryParams, queryParams), API_HANDLER_AUTH_PARAME) {
        API_HANDLER_QUERY_PARAM(query, VehicleQuery, queryParams);
        return createDtoResponse(Status::CODE_200, execQueryVehiclePage(query));
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif
