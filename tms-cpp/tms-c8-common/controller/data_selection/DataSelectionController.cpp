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
#include <stdexcept>
#include "service/data_selection/DataSelectionService.h"
#include <exception>
#include <iostream>
#include <charconv>
#include "URIUtil.h"

namespace {
	// Read one pagination value from the raw query string, reject non numeric or out of range
	uint64_t readNumber(const std::string& value, uint64_t min, uint64_t max, const char* message)
	{
		uint64_t number = 0;
		const auto end = value.data() + value.size();
		const auto parsed = std::from_chars(value.data(), end, number);
		OATPP_ASSERT_HTTP(parsed.ec == std::errc{} && parsed.ptr == end &&
			number >= min && number <= max, Status::CODE_400, message);
		return number;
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

TrailerNamePageJsonVO::Wrapper DataSelectionController::execTrailerNames(
    const QueryParams& params, const PayloadDTO& payload)
{
    auto query = TrailerNameQuery::createShared();
    for (const auto& param : params.getAll())
    {
        const auto key = param.first.toString();
        const auto raw = param.second.getMemoryHandle().get();
        const auto value = URIUtil::urlDecode(raw->c_str());
        if (key == "pageIndex")
        {
            query->pageIndex = readNumber(value, 1, 1000000000, "invalid pageIndex");
        }
        else if (key == "pageSize")
        {
            query->pageSize = readNumber(value, 1, 100, "invalid pageSize");
        }
        else if (key == "bracketNo")
        {
            query->bracketNo = value;
        }
    }

    const std::string keyword = query->bracketNo.getValue("");
    const auto length = std::count_if(keyword.begin(), keyword.end(),
        [](unsigned char c) { return (c & 0xc0) != 0x80; });
    OATPP_ASSERT_HTTP(length <= 200, Status::CODE_400,
        "bracketNo must be at most 200 characters");

    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403,
        "enterprise is required");

    try
    {
        auto page = DataSelectionService().listTrailerNames(query, enterpriseId);
        auto result = TrailerNamePageJsonVO::createShared();
        result->success(page);
        return result;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Trailer name query failed: " << error.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "trailer name query failed");
    }
}

FleetNamePageJsonVO::Wrapper DataSelectionController::execFleetNames(
    const QueryParams& params,
    const PayloadDTO& payload)
{
    auto query = FleetNameQuery::createShared();
    for (const auto& param : params.getAll())
    {
        const auto key = param.first.toString();
        const auto raw = param.second.getMemoryHandle().get();
        const auto value = URIUtil::urlDecode(raw->c_str());
        if (key == "pageIndex")
        {
            query->pageIndex = readNumber(value, 1, 1000000000, "invalid pageIndex");
        }
        else if (key == "pageSize")
        {
            query->pageSize = readNumber(value, 1, 100, "invalid pageSize");
        }
        else if (key == "fleetName")
        {
            query->fleetName = value;
        }
    }

    const std::string keyword = query->fleetName.getValue("");
    const auto length = std::count_if(keyword.begin(), keyword.end(),
        [](unsigned char c) { return (c & 0xc0) != 0x80; });
    OATPP_ASSERT_HTTP(length <= 200, Status::CODE_400,
        "fleetName must be at most 200 characters");

    const auto enterpriseId = payload.getEnterpriseId();
    OATPP_ASSERT_HTTP(enterpriseId > 0, Status::CODE_403,
        "enterprise is required");

    try
    {
        auto page = DataSelectionService().listFleetNames(query, enterpriseId);
        auto result = FleetNamePageJsonVO::createShared();
        result->success(page);
        return result;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Fleet name query failed: " << error.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "fleet name query failed");
    }
}

CarCostCategoryListJsonVO::Wrapper DataSelectionController::execQueryCarCostCategories(
    const CarCostCategoryQuery::Wrapper& query)
{
    try
    {
        auto rows = DataSelectionService().listCarCostCategories(query);
        auto result = CarCostCategoryListJsonVO::createShared();
        result->success(rows);
        return result;
    }
    catch (const std::invalid_argument& error)
    {
        // Validation and business rule errors are reported with the reason
        throw oatpp::web::protocol::http::HttpError(Status::CODE_400, error.what());
    }
    catch (const std::exception& error)
    {
        std::cerr << "Cost category query failed: " << error.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "cost category query failed");
    }
}

DictNameListJsonVO::Wrapper DataSelectionController::execQueryDictNames(const DictNameQuery::Wrapper& query)
{
    OATPP_ASSERT_HTTP(query, Status::CODE_400, "query is required");

    try
    {
        auto rows = DataSelectionService().listDictNames(query);
        auto result = DictNameListJsonVO::createShared();
        result->success(rows);
        return result;
    }
    catch (const std::invalid_argument& error)
    {
        // Validation and business rule errors are reported with the reason
        throw oatpp::web::protocol::http::HttpError(Status::CODE_400, error.what());
    }
    catch (const std::exception& error)
    {
        std::cerr << "Dictionary name query failed: " << error.what() << '\n';
        throw oatpp::web::protocol::http::HttpError(
            Status::CODE_500, "dictionary name query failed");
    }
}
