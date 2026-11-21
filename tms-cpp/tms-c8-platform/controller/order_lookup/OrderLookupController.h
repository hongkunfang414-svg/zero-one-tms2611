#pragma once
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
#ifndef _ORDER_LOOKUP_CONTROLLER_H_
#define _ORDER_LOOKUP_CONTROLLER_H_

#include "domain/vo/BaseJsonVO.h"
#include "domain/query/order_lookup/GoodsLookupQuery.h"
#include "domain/query/order_lookup/OrderListQuery.h"
#include "domain/dto/order_lookup/OrderLookupDTO.h"
#include "domain/vo/order_lookup/OrderLookupVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("order-lookup.tag")

/**
 * Order lookup controller of the platform side.
 * Supplies the option lists and the order list used by the order page.
 * Only the interface contract is defined here; the exec methods return an
 * "interface not implemented" status until the service layer is added.
 */
class OrderLookupController : public oatpp::web::server::api::ApiController
{
	API_ACCESS_DECLARE(OrderLookupController);

public:
	// 1.1 Describe the business type option interface
	ENDPOINT_INFO(queryBusinessTypes) {
		API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("order-lookup.business-types.summary"),
			BusinessTypesJsonVO::Wrapper, API_TAG);
		info->description = ZH_WORDS_GETTER("order-lookup.business-types.description");
		info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_400, "application/json");
		info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_401, "application/json");
#ifdef _RELEASE_DOC_
		appendResponseExample(info->description, execQueryBusinessTypes());
#endif
	}
	// 1.2 Bind the business type option interface
	API_HANDLER_ENDPOINT_NOPARAM_AUTH(API_M_GET, "/platform/orders/business-types",
		queryBusinessTypes, execQueryBusinessTypes());

	// 2.1 Describe the cabinet type option interface
	ENDPOINT_INFO(queryCabinetTypes) {
		API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("order-lookup.cabinet-types.summary"),
			CabinetTypesJsonVO::Wrapper, API_TAG);
		info->description = ZH_WORDS_GETTER("order-lookup.cabinet-types.description");
		info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_400, "application/json");
		info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_401, "application/json");
#ifdef _RELEASE_DOC_
		appendResponseExample(info->description, execQueryCabinetTypes());
#endif
	}
	// 2.2 Bind the cabinet type option interface
	API_HANDLER_ENDPOINT_NOPARAM_AUTH(API_M_GET, "/platform/orders/cabinet-types",
		queryCabinetTypes, execQueryCabinetTypes());

	// 3.1 Describe the goods name option interface
	ENDPOINT_INFO(queryGoods) {
		API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("order-lookup.goods.summary"),
			GoodsPageJsonVO::Wrapper, API_TAG);
		info->description = ZH_WORDS_GETTER("order-lookup.goods.description");
		API_DEF_QUERY_PARAM_BUILD(GoodsLookupQuery);
		describePagination(*info);
		info->queryParams["goodsKeyword"].addExample("matching",
			oatpp::String(ZH_WORDS_GETTER("order-lookup.example.goodsName")));
		info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_400, "application/json");
		info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_401, "application/json");
#ifdef _RELEASE_DOC_
		appendResponseExample(info->description, execQueryGoods(GoodsLookupQuery::createShared()));
#endif
	}
	// 3.2 Bind the goods name option interface
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/platform/orders/goods-options",
		queryGoods, GoodsLookupQuery, execQueryGoods(query));

	// 4.1 Describe the order list interface
	ENDPOINT_INFO(queryOrders) {
		API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("order-lookup.list.summary"),
			OrdersPageJsonVO::Wrapper, API_TAG);
		info->description = ZH_WORDS_GETTER("order-lookup.list.description");
		API_DEF_QUERY_PARAM_BUILD(OrderListQuery);
		describePagination(*info);
		info->queryParams["orderKeyword"].addExample("matching", oatpp::String("TDD202610220009"));
		info->queryParams["transportTypes"].addExample("format", oatpp::String("1,2"));
		info->queryParams["statuses"].addExample("format", oatpp::String("30,50"));
		info->queryParams["createdDate"].addExample("format", oatpp::String("2026-10-22"));
		info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_400, "application/json");
		info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_401, "application/json");
#ifdef _RELEASE_DOC_
		appendResponseExample(info->description, execQueryOrders(OrderListQuery::createShared()));
#endif
	}
	// 4.2 Bind the order list interface
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/platform/orders",
		queryOrders, OrderListQuery, execQueryOrders(query));

private:
	// Override the pagination parameter description with the order lookup dictionary entries
	static void describePagination(oatpp::web::server::api::Endpoint::Info& info);
#ifdef _RELEASE_DOC_
	// Append a JSON sample of the documented response to the endpoint description
	static void appendResponseExample(oatpp::String& description, const oatpp::Void& example);
#endif
	// Execute the business type option query
	BusinessTypesJsonVO::Wrapper execQueryBusinessTypes();
	// Execute the cabinet type option query
	CabinetTypesJsonVO::Wrapper execQueryCabinetTypes();
	// Execute the goods name option query
	GoodsPageJsonVO::Wrapper execQueryGoods(const GoodsLookupQuery::Wrapper& query);
	// Execute the order list query
	OrdersPageJsonVO::Wrapper execQueryOrders(const OrderListQuery::Wrapper& query);
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_ORDER_LOOKUP_CONTROLLER_H_
