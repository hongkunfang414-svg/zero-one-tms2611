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
#ifndef _CAR_COST_CATEGORY_DTO_
#define _CAR_COST_CATEGORY_DTO_

#include "domain/GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * In-transit cost category data returned to the client.
 */
class CarCostCategoryDTO : public oatpp::DTO
{
    DTO_INIT(CarCostCategoryDTO, DTO);

    API_DTO_FIELD_DEFAULT(Int64, categoryId, ZH_WORDS_GETTER("waybill.field.categoryId"));
    API_DTO_FIELD_DEFAULT(Int32, costType, ZH_WORDS_GETTER("waybill.field.costType"));
    API_DTO_FIELD_DEFAULT(String, categoryName, ZH_WORDS_GETTER("waybill.field.categoryName"));
    API_DTO_FIELD_DEFAULT(Int32, payMode, ZH_WORDS_GETTER("waybill.field.payMode"));
    API_DTO_FIELD_DEFAULT(Int32, sort, ZH_WORDS_GETTER("waybill.field.sort"));

public:
    CarCostCategoryDTO()
    {
        categoryId = 1;
        costType = 10;
        categoryName = "Cash cost";
        payMode = 1;
        sort = 10;
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_CAR_COST_CATEGORY_DTO_
