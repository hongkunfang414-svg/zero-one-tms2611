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
    if (query->pageIndex.getValue(0) == 0 || query->pageSize.getValue(0) == 0 ||
        query->pageSize.getValue(0) > 100)
    {
        result->setStatus(RS_PARAMS_INVALID);
        return result;
    }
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
    if (query->pageIndex.getValue(0) == 0 || query->pageSize.getValue(0) == 0 ||
        query->pageSize.getValue(0) > 100)
    {
        result->setStatus(RS_PARAMS_INVALID);
        return result;
    }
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
        item->status = ZH_WORDS_GETTER("order-lookup.example.status");
        item->loadTime = "2026-11-19 09:00:00";
        item->unloadTime = "2026-11-19 18:00:00";
        page->addData(item);
    }
    result->success(page);
#endif
    return result;
}
