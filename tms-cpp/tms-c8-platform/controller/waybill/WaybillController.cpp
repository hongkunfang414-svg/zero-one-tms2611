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
#include "stdafx.h"
#include "WaybillController.h"

namespace
{
    CarCostCategoryDTO::Wrapper createCarCostCategoryExample()
    {
        return CarCostCategoryDTO::createShared();
    }

    WaybillDTO::Wrapper createWaybillExample()
    {
        return WaybillDTO::createShared();
    }

}

CarCostCategoryListJsonVO::Wrapper WaybillController::execQueryCarCostCategories(
    const CarCostCategoryQuery::Wrapper& query)
{
    auto rows = oatpp::List<CarCostCategoryDTO::Wrapper>::createShared();
    rows->push_back(createCarCostCategoryExample());

    auto result = CarCostCategoryListJsonVO::createShared();
    result->success(rows);
    return result;
}

WaybillPageJsonVO::Wrapper WaybillController::execQueryWaybills(const WaybillQuery::Wrapper& query)
{
    auto page = WaybillPageDTO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->total = 1;
    page->pages = 1;
    page->rows = {};
    page->rows->push_back(createWaybillExample());

    auto result = WaybillPageJsonVO::createShared();
    result->success(page);
    return result;
}

WaybillCostSummaryJsonVO::Wrapper WaybillController::execQueryWaybillCosts(const Int64& waybillId)
{
    auto summary = WaybillCostSummaryDTO::createShared();
    summary->waybillId = waybillId;

    auto result = WaybillCostSummaryJsonVO::createShared();
    result->success(summary);
    return result;
}

WaybillCostResultJsonVO::Wrapper WaybillController::execModifyWaybillCosts(
    const WaybillCostUpdateDTO::Wrapper& dto)
{
    auto data = WaybillCostResultDTO::createShared();
    data->waybillId = dto->waybillId;

    auto result = WaybillCostResultJsonVO::createShared();
    result->success(data);
    return result;
}
