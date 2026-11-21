/*
 Copyright Zero One Star. All rights reserved.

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
#include "OrderLookupController.h"
#include "URIUtil.h"

#include <charconv>
#include <cstdint>
#include <string_view>

namespace
{
using oatpp::web::protocol::http::QueryParams;

constexpr std::uint64_t MAX_PAGE_SIZE = 100;

template<class UInt>
bool parseUnsigned(std::string_view text, UInt& value)
{
    if (text.empty()) {
        return false;
    }
    const auto end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value);
    return parsed.ec == std::errc{} && parsed.ptr == end;
}

bool readPageValue(const QueryParams& params, const char* name, oatpp::UInt64& value)
{
    const auto raw = params.get(name);
    if (!raw) {
        return true;
    }
    std::uint64_t number = 0;
    if (!parseUnsigned(URIUtil::urlDecode(*raw), number) || number == 0) {
        return false;
    }
    value = number;
    return true;
}

bool readPagination(const QueryParams& params, PageQuery& query)
{
    return readPageValue(params, "pageIndex", query.pageIndex) &&
        readPageValue(params, "pageSize", query.pageSize) &&
        query.pageSize.getValue(0) <= MAX_PAGE_SIZE;
}

std::string readTextParam(const QueryParams& params, const char* name)
{
    const auto raw = params.get(name);
    return raw ? URIUtil::urlDecode(*raw) : std::string{};
}

bool isValidCodeList(std::string_view text)
{
    if (text.empty()) {
        return true;
    }
    while (true) {
        const auto comma = text.find(',');
        std::uint32_t code = 0;
        if (!parseUnsigned(text.substr(0, comma), code) || code > INT32_MAX) {
            return false;
        }
        if (comma == std::string_view::npos) {
            return true;
        }
        text.remove_prefix(comma + 1);
    }
}

bool isValidCalendarDate(std::string_view text)
{
    if (text.empty()) {
        return true;
    }
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        return false;
    }
    unsigned year = 0, month = 0, day = 0;
    if (!parseUnsigned(text.substr(0, 4), year) || !parseUnsigned(text.substr(5, 2), month) ||
        !parseUnsigned(text.substr(8, 2), day) || year == 0 || month < 1 || month > 12) {
        return false;
    }
    constexpr unsigned DAYS_PER_MONTH[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leapYear = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
    const unsigned maxDay = DAYS_PER_MONTH[month - 1] + (month == 2 && leapYear ? 1 : 0);
    return day >= 1 && day <= maxDay;
}
}

void OrderLookupController::describePagination(oatpp::web::server::api::Endpoint::Info& info)
{
    auto& pageIndex = info.queryParams["pageIndex"];
    pageIndex.description = ZH_WORDS_GETTER("order-lookup.field.pageIndex");
    pageIndex.required = false;
    auto& pageSize = info.queryParams["pageSize"];
    pageSize.description = ZH_WORDS_GETTER("order-lookup.field.pageSize");
    pageSize.required = false;
}

#ifdef _RELEASE_DOC_
void OrderLookupController::appendResponseExample(oatpp::String& description, const oatpp::Void& example) const
{
    // The bundled Swagger generator preserves endpoint descriptions.
    using namespace oatpp::parser::json::mapping;
    auto config = Serializer::Config::createShared();
    config->useBeautifier = true;
    const auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared(config, Deserializer::Config::createShared());
    const auto json = mapper->writeToString(example);
    description = *description + "\n\n```json\n" + *json + "\n```";
}
#endif

BusinessTypesJsonVO::Wrapper OrderLookupController::execQueryBusinessTypes()
{
    auto result = BusinessTypesJsonVO::createShared();
#ifndef _RELEASE_DOC_
    result->setStatus(RS_API_UN_IMPL);
#else
    auto item = BusinessTypeOptionDTO::createShared();
    item->businessTypeId = "10001";
    item->businessTypeName = ZH_WORDS_GETTER("order-lookup.example.businessTypeName");
    auto rows = oatpp::List<BusinessTypeOptionDTO::Wrapper>::createShared();
    rows->push_back(item);
    result->success(rows);
#endif
    return result;
}

CabinetTypesJsonVO::Wrapper OrderLookupController::execQueryCabinetTypes()
{
    auto result = CabinetTypesJsonVO::createShared();
#ifndef _RELEASE_DOC_
    result->setStatus(RS_API_UN_IMPL);
#else
    auto item = CabinetTypeOptionDTO::createShared();
    item->cabinetId = "20001";
    item->cabinetName = "20GP";
    auto rows = oatpp::List<CabinetTypeOptionDTO::Wrapper>::createShared();
    rows->push_back(item);
    result->success(rows);
#endif
    return result;
}

GoodsPageJsonVO::Wrapper OrderLookupController::execQueryGoods(const GoodsLookupQuery::Wrapper& query)
{
    auto result = GoodsPageJsonVO::createShared();
#ifndef _RELEASE_DOC_
    result->setStatus(RS_API_UN_IMPL);
#else
    auto page = GoodsPageDTO::createShared();
    page->rows = oatpp::List<GoodsOptionDTO::Wrapper>::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->total = 1;
    page->calcPages();
    if (query->pageIndex == 1)
    {
        auto item = GoodsOptionDTO::createShared();
        item->goodsId = "30001";
        item->goodsName = ZH_WORDS_GETTER("order-lookup.example.goodsName");
        item->goodsType = ZH_WORDS_GETTER("order-lookup.example.goodsType");
        page->addData(item);
    }
    result->success(page);
#endif
    return result;
}

OrdersPageJsonVO::Wrapper OrderLookupController::execQueryOrders(const OrderListQuery::Wrapper& query)
{
    auto result = OrdersPageJsonVO::createShared();
#ifndef _RELEASE_DOC_
    result->setStatus(RS_API_UN_IMPL);
#else
    auto page = OrderPageDTO::createShared();
    page->rows = oatpp::List<OrderSummaryDTO::Wrapper>::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->total = 1;
    page->calcPages();
    if (query->pageIndex == 1)
    {
        auto item = OrderSummaryDTO::createShared();
        item->orderId = "40001";
        item->orderNo = "DOC-ORDER-001";
        item->shipperShortName = ZH_WORDS_GETTER("order-lookup.example.shipperName");
        item->dispatcherName = ZH_WORDS_GETTER("order-lookup.example.dispatcherName");
        item->status = 30;
        item->statusName = ZH_WORDS_GETTER("order-lookup.example.statusName");
        item->loadTime = "2026-11-19 09:00:00";
        item->unloadTime = "2026-11-19 18:00:00";
        page->addData(item);
    }
    result->success(page);
#endif
    return result;
}

GoodsPageJsonVO::Wrapper OrderLookupController::execQueryGoods(const QueryParams& params)
{
    const auto query = GoodsLookupQuery::createShared();
    if (!readPagination(params, *query.get())) {
        auto result = GoodsPageJsonVO::createShared();
        result->setStatus(RS_PARAMS_INVALID);
        return result;
    }
    query->keyword = readTextParam(params, "keyword");
    return execQueryGoods(query);
}

OrdersPageJsonVO::Wrapper OrderLookupController::execQueryOrders(const QueryParams& params)
{
    const auto query = OrderListQuery::createShared();
    query->keyword = readTextParam(params, "keyword");
    query->transportTypes = readTextParam(params, "transportTypes");
    query->statuses = readTextParam(params, "statuses");
    query->createdDate = readTextParam(params, "createdDate");
    if (!readPagination(params, *query.get()) || !isValidCodeList(*query->transportTypes) ||
        !isValidCodeList(*query->statuses) || !isValidCalendarDate(*query->createdDate)) {
        auto result = OrdersPageJsonVO::createShared();
        result->setStatus(RS_PARAMS_INVALID);
        return result;
    }
    return execQueryOrders(query);
}
