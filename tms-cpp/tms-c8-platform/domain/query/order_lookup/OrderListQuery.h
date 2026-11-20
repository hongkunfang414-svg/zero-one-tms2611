#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 Licensed under the Apache License, Version 2.0.
 See https://www.apache.org/licenses/LICENSE-2.0 for the license.
*/

#ifndef TMS_C8_ORDER_LIST_QUERY_H
#define TMS_C8_ORDER_LIST_QUERY_H

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

// Filter values remain optional until the team confirms their business codes.
class OrderListQuery : public PageQuery
{
    DTO_INIT(OrderListQuery, PageQuery);

    API_DTO_FIELD(String, keyword, ZH_WORDS_GETTER("order-lookup.field.keyword"), false, "");

    // The shared query binder accepts scalar values, so multi-select codes use CSV.
    API_DTO_FIELD(String, transportTypes, ZH_WORDS_GETTER("order-lookup.field.transportTypes"), false, "");
    API_DTO_FIELD(String, statuses, ZH_WORDS_GETTER("order-lookup.field.statuses"), false, "");

    // One calendar date in YYYY-MM-DD form; the business time zone is team-defined.
    API_DTO_FIELD(String, createdDate, ZH_WORDS_GETTER("order-lookup.field.createdDate"), false, "");
};

#include OATPP_CODEGEN_END(DTO)

#endif // TMS_C8_ORDER_LIST_QUERY_H
