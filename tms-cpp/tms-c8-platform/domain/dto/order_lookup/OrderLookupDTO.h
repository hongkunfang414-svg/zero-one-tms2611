#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0.
 See https://www.apache.org/licenses/LICENSE-2.0 for the license.
*/

#ifndef TMS_C8_ORDER_LOOKUP_DTO_H
#define TMS_C8_ORDER_LOOKUP_DTO_H

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class BusinessTypeOptionDTO : public oatpp::DTO
{
    DTO_INIT(BusinessTypeOptionDTO, DTO);

    API_DTO_FIELD_REQUIRE(String, businessTypeId, ZH_WORDS_GETTER("order-lookup.field.businessTypeId"), true);
    API_DTO_FIELD_REQUIRE(String, businessTypeName, ZH_WORDS_GETTER("order-lookup.field.businessTypeName"), true);
};

class CabinetTypeOptionDTO : public oatpp::DTO
{
    DTO_INIT(CabinetTypeOptionDTO, DTO);

    API_DTO_FIELD_REQUIRE(String, cabinetId, ZH_WORDS_GETTER("order-lookup.field.cabinetId"), true);
    API_DTO_FIELD_REQUIRE(String, cabinetName, ZH_WORDS_GETTER("order-lookup.field.cabinetName"), true);
};

class GoodsOptionDTO : public oatpp::DTO
{
    DTO_INIT(GoodsOptionDTO, DTO);

    API_DTO_FIELD_REQUIRE(String, goodsId, ZH_WORDS_GETTER("order-lookup.field.goodsId"), true);
    API_DTO_FIELD_REQUIRE(String, goodsName, ZH_WORDS_GETTER("order-lookup.field.goodsName"), true);
    API_DTO_FIELD_REQUIRE(String, goodsType, ZH_WORDS_GETTER("order-lookup.field.goodsType"), true);
};

class OrderSummaryDTO : public oatpp::DTO
{
    DTO_INIT(OrderSummaryDTO, DTO);

    API_DTO_FIELD_REQUIRE(String, orderId, ZH_WORDS_GETTER("order-lookup.field.orderId"), true);
    API_DTO_FIELD_REQUIRE(String, orderNo, ZH_WORDS_GETTER("order-lookup.field.orderNo"), true);
    API_DTO_FIELD_REQUIRE(String, shipperShortName, ZH_WORDS_GETTER("order-lookup.field.shipperShortName"), true);
    API_DTO_FIELD_REQUIRE(String, dispatcherName, ZH_WORDS_GETTER("order-lookup.field.dispatcherName"), true);
    API_DTO_FIELD_REQUIRE(Int32, status, ZH_WORDS_GETTER("order-lookup.field.status"), true);
    API_DTO_FIELD_REQUIRE(String, statusName, ZH_WORDS_GETTER("order-lookup.field.statusName"), true);
    API_DTO_FIELD_REQUIRE(String, loadTime, ZH_WORDS_GETTER("order-lookup.field.loadTime"), false);
    API_DTO_FIELD_REQUIRE(String, unloadTime, ZH_WORDS_GETTER("order-lookup.field.unloadTime"), false);
};

class GoodsPageDTO : public PageDTO<GoodsOptionDTO::Wrapper>
{
    DTO_INIT(GoodsPageDTO, PageDTO<GoodsOptionDTO::Wrapper>);

public:
    GoodsPageDTO() {
        pageSize = 10;
    }
};

class OrderPageDTO : public PageDTO<OrderSummaryDTO::Wrapper>
{
    DTO_INIT(OrderPageDTO, PageDTO<OrderSummaryDTO::Wrapper>);

public:
    OrderPageDTO() {
        pageSize = 10;
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // TMS_C8_ORDER_LOOKUP_DTO_H
