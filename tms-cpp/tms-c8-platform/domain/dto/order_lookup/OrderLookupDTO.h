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

// All initial values below are synthetic contract examples, not database records.
class BusinessTypeOptionDTO : public oatpp::DTO
{
    DTO_INIT(BusinessTypeOptionDTO, DTO);

    DTO_FIELD(String, businessTypeId) = "10001";
    DTO_FIELD_INFO(businessTypeId) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.businessTypeId");
    }

    DTO_FIELD(String, businessTypeName) = "Demo business type";
    DTO_FIELD_INFO(businessTypeName) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.businessTypeName");
    }
};

class CabinetTypeOptionDTO : public oatpp::DTO
{
    DTO_INIT(CabinetTypeOptionDTO, DTO);

    DTO_FIELD(String, cabinetId) = "20001";
    DTO_FIELD_INFO(cabinetId) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.cabinetId");
    }

    DTO_FIELD(String, cabinetName) = "20GP";
    DTO_FIELD_INFO(cabinetName) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.cabinetName");
    }
};

class GoodsOptionDTO : public oatpp::DTO
{
    DTO_INIT(GoodsOptionDTO, DTO);

    DTO_FIELD(String, goodsId) = "30001";
    DTO_FIELD_INFO(goodsId) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.goodsId");
    }

    DTO_FIELD(String, goodsName) = "Demo goods";
    DTO_FIELD_INFO(goodsName) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.goodsName");
    }

    DTO_FIELD(String, goodsType) = "Demo goods type";
    DTO_FIELD_INFO(goodsType) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.goodsType");
    }
};

class OrderSummaryDTO : public oatpp::DTO
{
    DTO_INIT(OrderSummaryDTO, DTO);

    DTO_FIELD(String, orderId) = "40001";
    DTO_FIELD_INFO(orderId) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.orderId");
    }

    DTO_FIELD(String, orderNo) = "DOC-ORDER-001";
    DTO_FIELD_INFO(orderNo) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.orderNo");
    }

    DTO_FIELD(String, shipperShortName) = "Demo shipper";
    DTO_FIELD_INFO(shipperShortName) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.shipperShortName");
    }

    DTO_FIELD(String, dispatcherName) = "Demo dispatcher";
    DTO_FIELD_INFO(dispatcherName) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.dispatcherName");
    }

    // The formal status-code dictionary will be agreed with the team.
    DTO_FIELD(String, status) = "DEMO_STATUS";
    DTO_FIELD_INFO(status) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.status");
    }

    DTO_FIELD(String, loadTime) = "2026-11-19 09:00:00";
    DTO_FIELD_INFO(loadTime) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.loadTime");
    }

    DTO_FIELD(String, unloadTime) = "2026-11-19 18:00:00";
    DTO_FIELD_INFO(unloadTime) {
        info->description = ZH_WORDS_GETTER("order-lookup.field.unloadTime");
    }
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
