#pragma once

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include OATPP_CODEGEN_BEGIN(DTO)

class FleetNameQuery : public PageQuery {
    DTO_INIT(FleetNameQuery, PageQuery);
    DTO_FIELD(String, fleetName) = "";
    DTO_FIELD_INFO(fleetName) {
        info->description = ZH_WORDS_GETTER("data-selection.field.fleetName");
        info->required = false;
    }
};
#include OATPP_CODEGEN_END(DTO)