#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: zhouyiyekaixin
 @Date: 2026/11/19 10:00:00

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
#ifndef _WAYBILL_CONTROLLER_H_
#define _WAYBILL_CONTROLLER_H_

#include "domain/query/waybill/CarCostCategoryQuery.h"
#include "domain/query/waybill/WaybillQuery.h"
#include "domain/vo/waybill/CarCostCategoryVO.h"
#include "domain/vo/waybill/WaybillVO.h"
#include "domain/vo/waybill/WaybillCostVO.h"
#include "domain/dto/waybill/WaybillCostUpdateDTO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("waybill.tag")

class WaybillController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(WaybillController);

public:
    API_DEF_ENDPOINT_INFO_QUERY(
        ZH_WORDS_GETTER("waybill.query-car-cost-category.summary"),
        queryCarCostCategories,
        CarCostCategoryQuery,
        CarCostCategoryListJsonVO::Wrapper,
        API_TAG);
    API_HANDLER_ENDPOINT_QUERY(
        API_M_GET,
        "/car/cost/category/query",
        queryCarCostCategories,
        CarCostCategoryQuery,
        execQueryCarCostCategories(query));

    API_DEF_ENDPOINT_INFO_QUERY(
        ZH_WORDS_GETTER("waybill.query.summary"),
        queryWaybills,
        WaybillQuery,
        WaybillPageJsonVO::Wrapper,
        API_TAG);
    API_HANDLER_ENDPOINT_QUERY(
        API_M_GET,
        "/waybill/query",
        queryWaybills,
        WaybillQuery,
        execQueryWaybills(query));

    API_DEF_ENDPOINT_INFO(
        ZH_WORDS_GETTER("waybill.query-cost.summary"),
        queryWaybillCosts,
        WaybillCostSummaryJsonVO::Wrapper,
        API_TAG,
        info->pathParams["waybillId"].addExample("default", oatpp::Int64(10001));
    );
    API_HANDLER_ENDPOINT(
        API_M_GET,
        "/waybill/cost/{waybillId}",
        queryWaybillCosts,
        PATH(Int64, waybillId),
        execQueryWaybillCosts(waybillId));

    API_DEF_ENDPOINT_INFO(
        ZH_WORDS_GETTER("waybill.modify-cost.summary"),
        modifyWaybillCosts,
        WaybillCostResultJsonVO::Wrapper,
        API_TAG);
    API_HANDLER_ENDPOINT(
        API_M_POST,
        "/waybill/cost/modify",
        modifyWaybillCosts,
        BODY_DTO(WaybillCostUpdateDTO::Wrapper, dto),
        execModifyWaybillCosts(dto));

private:
    CarCostCategoryListJsonVO::Wrapper execQueryCarCostCategories(const CarCostCategoryQuery::Wrapper& query);
    WaybillPageJsonVO::Wrapper execQueryWaybills(const WaybillQuery::Wrapper& query);
    WaybillCostSummaryJsonVO::Wrapper execQueryWaybillCosts(const Int64& waybillId);
    WaybillCostResultJsonVO::Wrapper execModifyWaybillCosts(const WaybillCostUpdateDTO::Wrapper& dto);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_WAYBILL_CONTROLLER_H_
