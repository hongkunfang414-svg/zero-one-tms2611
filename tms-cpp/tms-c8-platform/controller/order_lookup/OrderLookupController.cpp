/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/21 21:50:00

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
void OrderLookupController::appendResponseExample(oatpp::String& description, const oatpp::Void& example)
{
	// The bundled Swagger generator preserves endpoint descriptions.
	// Qualify the mapper types explicitly: unqualified names would resolve to the
	// controller member functions inherited from ApiController.
	auto config = oatpp::parser::json::mapping::Serializer::Config::createShared();
	config->useBeautifier = true;
	const auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared(
		config, oatpp::parser::json::mapping::Deserializer::Config::createShared());
	const auto json = mapper->writeToString(example);
	description = *description + "\n\n```json\n" + *json + "\n```";
}
#endif

BusinessTypesJsonVO::Wrapper OrderLookupController::execQueryBusinessTypes()
{
	auto result = BusinessTypesJsonVO::createShared();
#ifndef _RELEASE_DOC_
	// Contract stage only: the service layer is not connected yet.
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
	// Contract stage only: the service layer is not connected yet.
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
	// Contract stage only: the service layer is not connected yet.
	(void)query;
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
	// Contract stage only: the service layer is not connected yet.
	(void)query;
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
		item->orderNo = "TDD202610220009";
		item->shipperShortName = ZH_WORDS_GETTER("order-lookup.example.shipperName");
		item->dispatcherName = ZH_WORDS_GETTER("order-lookup.example.dispatcherName");
		item->status = 30;
		item->statusName = ZH_WORDS_GETTER("order-lookup.example.statusName");
		item->loadTime = "2026-10-22 11:44:00";
		item->unloadTime = "2026-10-23 11:44:00";
		page->addData(item);
	}
	result->success(page);
#endif
	return result;
}
