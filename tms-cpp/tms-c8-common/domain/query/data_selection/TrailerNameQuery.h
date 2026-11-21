#pragma once

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include OATPP_CODEGEN_BEGIN(DTO)
class TrailerNameQuery : public PageQuery {
    DTO_INIT(TrailerNameQuery, PageQuery);
    DTO_FIELD(String, bracketNo) = "";
    DTO_FIELD_INFO(bracketNo) {
        info->description = ZH_WORDS_GETTER("data-selection.field.bracketNo");
        info->required = false;
    }
};
#include OATPP_CODEGEN_END(DTO)
