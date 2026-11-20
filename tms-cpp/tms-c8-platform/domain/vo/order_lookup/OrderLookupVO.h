#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0.
 See https://www.apache.org/licenses/LICENSE-2.0 for the license.
*/

#ifndef TMS_C8_ORDER_LOOKUP_VO_H
#define TMS_C8_ORDER_LOOKUP_VO_H

#include "../../dto/order_lookup/OrderLookupDTO.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Shared code/message/data responses for the four order lookup operations.
class BusinessTypesJsonVO : public JsonVO<oatpp::List<BusinessTypeOptionDTO::Wrapper>>
{
    DTO_INIT(BusinessTypesJsonVO, JsonVO<oatpp::List<BusinessTypeOptionDTO::Wrapper>>);
};

class CabinetTypesJsonVO : public JsonVO<oatpp::List<CabinetTypeOptionDTO::Wrapper>>
{
    DTO_INIT(CabinetTypesJsonVO, JsonVO<oatpp::List<CabinetTypeOptionDTO::Wrapper>>);
};

class GoodsPageJsonVO : public JsonVO<GoodsPageDTO::Wrapper>
{
    DTO_INIT(GoodsPageJsonVO, JsonVO<GoodsPageDTO::Wrapper>);
};

class OrdersPageJsonVO : public JsonVO<OrderPageDTO::Wrapper>
{
    DTO_INIT(OrdersPageJsonVO, JsonVO<OrderPageDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // TMS_C8_ORDER_LOOKUP_VO_H
