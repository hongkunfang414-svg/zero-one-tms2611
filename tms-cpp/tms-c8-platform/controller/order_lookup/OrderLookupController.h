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
#ifndef TMS_C8_ORDER_LOOKUP_CONTROLLER_H
#define TMS_C8_ORDER_LOOKUP_CONTROLLER_H

#include "domain/query/order_lookup/GoodsLookupQuery.h"
#include "domain/query/order_lookup/OrderListQuery.h"
#include "domain/vo/order_lookup/OrderLookupVO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("order-lookup.tag")

class OrderLookupController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(OrderLookupController);

public:
    ENDPOINT_INFO(queryBusinessTypes) {
        API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("order-lookup.business-types.summary"),
            BusinessTypesJsonVO::Wrapper, API_TAG);
        info->description = ZH_WORDS_GETTER("order-lookup.business-types.detail");
#ifdef _RELEASE_DOC_
        appendResponseExample(info->description, execQueryBusinessTypes());
#endif
    }
    API_HANDLER_ENDPOINT_NOPARAM_AUTH(API_M_GET, "/platform/orders/business-types",
        queryBusinessTypes, execQueryBusinessTypes());

    ENDPOINT_INFO(queryCabinetTypes) {
        API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("order-lookup.cabinet-types.summary"),
            CabinetTypesJsonVO::Wrapper, API_TAG);
        info->description = ZH_WORDS_GETTER("order-lookup.cabinet-types.detail");
#ifdef _RELEASE_DOC_
        appendResponseExample(info->description, execQueryCabinetTypes());
#endif
    }
    API_HANDLER_ENDPOINT_NOPARAM_AUTH(API_M_GET, "/platform/orders/cabinet-types",
        queryCabinetTypes, execQueryCabinetTypes());

    ENDPOINT_INFO(queryGoods) {
        API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("order-lookup.goods.summary"),
            GoodsPageJsonVO::Wrapper, API_TAG);
        info->description = ZH_WORDS_GETTER("order-lookup.goods.detail");
        API_DEF_QUERY_PARAM_BUILD(GoodsLookupQuery);
        describePagination(*info);
        info->queryParams["keyword"].addExample("matching", oatpp::String(ZH_WORDS_GETTER("order-lookup.example.goodsName")));
#ifdef _RELEASE_DOC_
        appendResponseExample(info->description, execQueryGoods(GoodsLookupQuery::createShared()));
#endif
    }
    API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/platform/orders/goods-options",
        queryGoods, QUERIES(QueryParams, queryParams), execQueryGoods(queryParams));

    ENDPOINT_INFO(queryOrders) {
        API_DEF_ADD_COMMON_AUTH(ZH_WORDS_GETTER("order-lookup.list.summary"),
            OrdersPageJsonVO::Wrapper, API_TAG);
        info->description = ZH_WORDS_GETTER("order-lookup.list.detail");
        API_DEF_QUERY_PARAM_BUILD(OrderListQuery);
        describePagination(*info);
        info->queryParams["keyword"].addExample("matching", oatpp::String("DOC-ORDER"));
        info->queryParams["transportTypes"].addExample("format", oatpp::String("1,2"));
        info->queryParams["statuses"].addExample("selection", oatpp::String("30,50"));
        info->queryParams["createdDate"].addExample("format", oatpp::String("2026-11-19"));
#ifdef _RELEASE_DOC_
        appendResponseExample(info->description, execQueryOrders(OrderListQuery::createShared()));
#endif
    }
    API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/platform/orders",
        queryOrders, QUERIES(QueryParams, queryParams), execQueryOrders(queryParams));

private:
    static void describePagination(oatpp::web::server::api::Endpoint::Info& info);
#ifdef _RELEASE_DOC_
    void appendResponseExample(oatpp::String& description, const oatpp::Void& example) const;
#endif
    BusinessTypesJsonVO::Wrapper execQueryBusinessTypes();
    CabinetTypesJsonVO::Wrapper execQueryCabinetTypes();
    GoodsPageJsonVO::Wrapper execQueryGoods(const QueryParams& params);
    OrdersPageJsonVO::Wrapper execQueryOrders(const QueryParams& params);
    GoodsPageJsonVO::Wrapper execQueryGoods(const GoodsLookupQuery::Wrapper& query);
    OrdersPageJsonVO::Wrapper execQueryOrders(const OrderListQuery::Wrapper& query);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif
