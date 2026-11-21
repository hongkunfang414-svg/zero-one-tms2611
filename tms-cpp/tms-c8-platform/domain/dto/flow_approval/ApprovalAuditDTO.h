#pragma once

#include "../../GlobalInclude.h"
#include OATPP_CODEGEN_BEGIN(DTO)

class ApprovalAuditDTO : public oatpp::DTO {
    DTO_INIT(ApprovalAuditDTO, DTO);
    DTO_FIELD(String, instanceId);
    DTO_FIELD_INFO(instanceId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.instanceId");
        info->required = true;
    }
    DTO_FIELD(Int32, auditStatus);
    DTO_FIELD_INFO(auditStatus) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.auditDecision");
        info->required = true;
    }
    DTO_FIELD(String, auditRemark) = "";
    DTO_FIELD_INFO(auditRemark) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.auditRemark");
        info->required = false;
    }
    DTO_FIELD(String, extData) = "{}";
    DTO_FIELD_INFO(extData) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extData");
        info->required = false;
    }
};
class ApprovalAuditResultDTO : public oatpp::DTO {
    DTO_INIT(ApprovalAuditResultDTO, DTO);
    DTO_FIELD(String, instanceId) = "3001";
    DTO_FIELD_INFO(instanceId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.instanceId");
        info->required = true;
    }
    DTO_FIELD(Int32, submittedAuditStatus) = 3;
    DTO_FIELD_INFO(submittedAuditStatus) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.submittedAuditStatus");
        info->required = true;
    }
    DTO_FIELD(Boolean, persisted) = false;
    DTO_FIELD_INFO(persisted) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.persisted");
        info->required = true;
    }
};
#include OATPP_CODEGEN_END(DTO)
