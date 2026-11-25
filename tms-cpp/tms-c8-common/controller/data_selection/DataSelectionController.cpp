/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 13:40:00

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#include "stdafx.h"
#include "DataSelectionController.h"
#include "service/data_selection/AreaService.h"
#include "service/data_selection/ShipperService.h"
#include "service/data_selection/DriverService.h"
#include "service/data_selection/VehicleService.h"
#include <algorithm>
#include <string>
#include <vector>

namespace {
template<class Row, class Page, class VO>
typename VO::Wrapper mockPage(std::vector<Row> rows, v_uint64 pageIndex, v_uint64 pageSize) {
    auto page = Page::createShared();
    page->pageIndex = pageIndex;
    page->pageSize = pageSize;
    page->total = static_cast<v_int64>(rows.size());
    page->calcPages();
    page->rows = {};
    const auto start = (pageIndex - 1) * pageSize;
    for (auto i = start; i < rows.size() && i - start < pageSize; ++i) page->rows->push_back(rows[i]);
    auto result = VO::createShared();
    result->success(page);
    result->message = ZH_WORDS_GETTER("data-selection.mock");
    return result;
}
}

AreaJsonVO::Wrapper DataSelectionController::execQueryAreaChildren(const AreaQuery::Wrapper& query)
{
    return AreaService().queryAreaChildren(query);
}

ShipperJsonVO::Wrapper DataSelectionController::execQueryShipperPage(
    const ShipperQuery::Wrapper& query, const PayloadDTO& payload)
{
    OATPP_ASSERT_HTTP(query->pageIndex >= 1 && query->pageIndex <= 1000000000 &&
        query->pageSize >= 1 && query->pageSize <= 100, Status::CODE_400, "invalid pagination");

    const std::string keyword = query->consignor.getValue("");
    const auto length = std::count_if(keyword.begin(), keyword.end(),
        [](unsigned char c) { return (c & 0xc0) != 0x80; });
    OATPP_ASSERT_HTTP(length <= 200, Status::CODE_400, "name condition must be at most 200 characters");

    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403, "enterprise is required");

    return ShipperService().queryShipperPage(query, enterpriseId);
}


DriverJsonVO::Wrapper DataSelectionController::execQueryDriverPage(
    const DriverQuery::Wrapper& query, const PayloadDTO& payload)
{
    OATPP_ASSERT_HTTP(query->pageIndex >= 1 && query->pageIndex <= 1000000000 &&
        query->pageSize >= 1 && query->pageSize <= 100, Status::CODE_400, "invalid pagination");

    const std::string driverName = query->driverName.getValue("");
    const auto length = std::count_if(driverName.begin(), driverName.end(),
        [](unsigned char c) { return (c & 0xc0) != 0x80; });
    OATPP_ASSERT_HTTP(length <= 200, Status::CODE_400, "name condition must be at most 200 characters");

    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403, "enterprise is required");

    return DriverService().queryDriverPage(query, enterpriseId);
}


VehicleJsonVO::Wrapper DataSelectionController::execQueryVehiclePage(
    const VehicleQuery::Wrapper& query, const PayloadDTO& payload)
{
    OATPP_ASSERT_HTTP(query->pageIndex >= 1 && query->pageIndex <= 1000000000 &&
        query->pageSize >= 1 && query->pageSize <= 100, Status::CODE_400, "invalid pagination");

    const std::string vehicleNumber = query->vehicleNumber.getValue("");
    const auto length = std::count_if(vehicleNumber.begin(), vehicleNumber.end(),
        [](unsigned char c) { return (c & 0xc0) != 0x80; });
    OATPP_ASSERT_HTTP(length <= 200, Status::CODE_400, "name condition must be at most 200 characters");

    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403, "enterprise is required");

    return VehicleService().queryVehiclePage(query, enterpriseId);
}


TrailerNamePageJsonVO::Wrapper DataSelectionController::execTrailerNames(const TrailerNameQuery::Wrapper& query)
{
    OATPP_ASSERT_HTTP(query->pageIndex >= 1 && query->pageIndex <= 1000000000 &&
        query->pageSize >= 1 && query->pageSize <= 100, Status::CODE_400, "invalid pagination");
    const std::string keyword = query->bracketNo.getValue("");
    const auto length = std::count_if(keyword.begin(), keyword.end(), [](unsigned char c) { return (c & 0xc0) != 0x80; });
    OATPP_ASSERT_HTTP(length <= 200, Status::CODE_400, "name condition must be at most 200 characters");
    std::vector<TrailerNameDTO::Wrapper> rows;
    {
        auto row = TrailerNameDTO::createShared();
        row->bracketId = "1001";
        row->bracketNo = ZH_WORDS_GETTER("data-selection.mockData.trailerNo1");
        if (row->bracketNo->find(keyword) != std::string::npos) rows.push_back(row);
    }
    {
        auto row = TrailerNameDTO::createShared();
        row->bracketId = "1002";
        row->bracketNo = ZH_WORDS_GETTER("data-selection.mockData.trailerNo2");
        if (row->bracketNo->find(keyword) != std::string::npos) rows.push_back(row);
    }
    {
        auto row = TrailerNameDTO::createShared();
        row->bracketId = "1003";
        row->bracketNo = ZH_WORDS_GETTER("data-selection.mockData.trailerNo3");
        if (row->bracketNo->find(keyword) != std::string::npos) rows.push_back(row);
    }
    return mockPage<TrailerNameDTO::Wrapper, TrailerNamePageDTO, TrailerNamePageJsonVO>(
        rows, query->pageIndex.getValue(1), query->pageSize.getValue(10));
}

FleetNamePageJsonVO::Wrapper DataSelectionController::execFleetNames(const FleetNameQuery::Wrapper& query)
{
    OATPP_ASSERT_HTTP(query->pageIndex >= 1 && query->pageIndex <= 1000000000 &&
        query->pageSize >= 1 && query->pageSize <= 100, Status::CODE_400, "invalid pagination");
    const std::string keyword = query->fleetName.getValue("");
    const auto length = std::count_if(keyword.begin(), keyword.end(), [](unsigned char c) { return (c & 0xc0) != 0x80; });
    OATPP_ASSERT_HTTP(length <= 200, Status::CODE_400, "name condition must be at most 200 characters");
    std::vector<FleetNameDTO::Wrapper> rows;
    {
        auto row = FleetNameDTO::createShared();
        row->fleetId = "2001";
        row->fleetName = ZH_WORDS_GETTER("data-selection.mockData.fleetName1");
        if (row->fleetName->find(keyword) != std::string::npos) rows.push_back(row);
    }
    {
        auto row = FleetNameDTO::createShared();
        row->fleetId = "2002";
        row->fleetName = ZH_WORDS_GETTER("data-selection.mockData.fleetName2");
        if (row->fleetName->find(keyword) != std::string::npos) rows.push_back(row);
    }
    {
        auto row = FleetNameDTO::createShared();
        row->fleetId = "2003";
        row->fleetName = ZH_WORDS_GETTER("data-selection.mockData.fleetName3");
        if (row->fleetName->find(keyword) != std::string::npos) rows.push_back(row);
    }
    return mockPage<FleetNameDTO::Wrapper, FleetNamePageDTO, FleetNamePageJsonVO>(
        rows, query->pageIndex.getValue(1), query->pageSize.getValue(10));
}

CarCostCategoryListJsonVO::Wrapper DataSelectionController::execQueryCarCostCategories(
    const CarCostCategoryQuery::Wrapper& query)
{
    // Stub data: the service layer will query the in-transit cost category table.
    (void)query;
    auto rows = oatpp::List<CarCostCategoryDTO::Wrapper>::createShared();
    rows->push_back(CarCostCategoryDTO::createShared());

    auto result = CarCostCategoryListJsonVO::createShared();
    result->success(rows);
    result->message = ZH_WORDS_GETTER("data-selection.mock");
    return result;
}

DictNameListJsonVO::Wrapper DataSelectionController::execQueryDictNames(const DictNameQuery::Wrapper& query)
{
    // Stub data: the service layer will query t_dict_key / t_dict_value by dictKeyCode.
    (void)query;
    auto rows = oatpp::List<DictValueDTO::Wrapper>::createShared();
    {
        auto row = DictValueDTO::createShared();
        row->dictValueId = 1;
        row->valueCode = "10";
        row->valueName = ZH_WORDS_GETTER("data-selection.mockData.dictValueName1");
        row->sort = 1;
        rows->push_back(row);
    }
    {
        auto row = DictValueDTO::createShared();
        row->dictValueId = 2;
        row->valueCode = "20";
        row->valueName = ZH_WORDS_GETTER("data-selection.mockData.dictValueName2");
        row->sort = 2;
        rows->push_back(row);
    }

    auto result = DictNameListJsonVO::createShared();
    result->success(rows);
    result->message = ZH_WORDS_GETTER("data-selection.mock");
    return result;
}
