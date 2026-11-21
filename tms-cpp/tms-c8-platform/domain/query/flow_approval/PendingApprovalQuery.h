#pragma once

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include OATPP_CODEGEN_BEGIN(DTO)
class PendingApprovalQuery : public PageQuery {
    DTO_INIT(PendingApprovalQuery, PageQuery);
    DTO_FIELD(String, searchWord) = "";
    DTO_FIELD_INFO(searchWord) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.searchWord");
        info->required = false;
    }
    DTO_FIELD(Int32, flowType) = 0;
    DTO_FIELD_INFO(flowType) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.flowType");
        info->required = false;
    }
    DTO_FIELD(String, submitStartDate) = "";
    DTO_FIELD_INFO(submitStartDate) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.submitStartDate");
        info->required = false;
    }
    DTO_FIELD(String, submitEndDate) = "";
    DTO_FIELD_INFO(submitEndDate) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.submitEndDate");
        info->required = false;
    }
};
#include OATPP_CODEGEN_END(DTO)
