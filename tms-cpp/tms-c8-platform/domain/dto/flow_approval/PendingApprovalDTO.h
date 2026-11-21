#pragma once

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"
#include OATPP_CODEGEN_BEGIN(DTO)

class PendingApprovalDTO : public oatpp::DTO {
    DTO_INIT(PendingApprovalDTO, DTO);
    DTO_FIELD(String, instanceId) = "3001";
    DTO_FIELD_INFO(instanceId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.instanceId");
        info->required = true;
    }
    DTO_FIELD(String, flowId) = "301";
    DTO_FIELD_INFO(flowId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.flowId");
        info->required = true;
    }
    DTO_FIELD(Int32, flowType) = 2;
    DTO_FIELD_INFO(flowType) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.flowType");
        info->required = true;
    }
    DTO_FIELD(Int32, auditStatus) = 2;
    DTO_FIELD_INFO(auditStatus) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.auditStatus");
        info->required = true;
    }
    DTO_FIELD(String, initiatorId) = "101";
    DTO_FIELD_INFO(initiatorId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.initiatorId");
        info->required = true;
    }
    DTO_FIELD(String, initiatorName) = ZH_WORDS_GETTER("flow-approval.mockData.initiatorName");
    DTO_FIELD_INFO(initiatorName) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.initiatorName");
        info->required = true;
    }
    DTO_FIELD(String, currentTaskId) = "401";
    DTO_FIELD_INFO(currentTaskId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.currentTaskId");
        info->required = true;
    }
    DTO_FIELD(String, currentTaskName) = ZH_WORDS_GETTER("flow-approval.mockData.currentTaskName");
    DTO_FIELD_INFO(currentTaskName) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.currentTaskName");
        info->required = true;
    }
    DTO_FIELD(String, currentHandlerNames) = ZH_WORDS_GETTER("flow-approval.mockData.currentHandlerNames");
    DTO_FIELD_INFO(currentHandlerNames) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.currentHandlerNames");
        info->required = true;
    }
    DTO_FIELD(String, currentOperateCode) = "NONE";
    DTO_FIELD_INFO(currentOperateCode) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.currentOperateCode");
        info->required = true;
    }
    DTO_FIELD(String, businessId) = "501";
    DTO_FIELD_INFO(businessId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.businessId");
        info->required = true;
    }
    DTO_FIELD(String, businessCode) = "OIL202611200001";
    DTO_FIELD_INFO(businessCode) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.businessCode");
        info->required = true;
    }
    DTO_FIELD(String, businessData) = "{}";
    DTO_FIELD_INFO(businessData) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.businessData");
        info->required = true;
    }
    DTO_FIELD(String, remark) = ZH_WORDS_GETTER("flow-approval.mockData.oilCardRemark");
    DTO_FIELD_INFO(remark) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.remark");
        info->required = true;
    }
    DTO_FIELD(String, createTime) = "2026-11-20 09:00:00";
    DTO_FIELD_INFO(createTime) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.createTime");
        info->required = true;
    }
    DTO_FIELD(String, extendField1) = "";
    DTO_FIELD_INFO(extendField1) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField1");
        info->required = true;
    }
    DTO_FIELD(String, extendFieldName1) = "";
    DTO_FIELD_INFO(extendFieldName1) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName1");
        info->required = true;
    }
    DTO_FIELD(String, extendField2) = "";
    DTO_FIELD_INFO(extendField2) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField2");
        info->required = true;
    }
    DTO_FIELD(String, extendFieldName2) = "";
    DTO_FIELD_INFO(extendFieldName2) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName2");
        info->required = true;
    }
    DTO_FIELD(String, extendField3) = "";
    DTO_FIELD_INFO(extendField3) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField3");
        info->required = true;
    }
    DTO_FIELD(String, extendFieldName3) = "";
    DTO_FIELD_INFO(extendFieldName3) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName3");
        info->required = true;
    }
    DTO_FIELD(String, extendField4) = "";
    DTO_FIELD_INFO(extendField4) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField4");
        info->required = true;
    }
    DTO_FIELD(String, extendFieldName4) = "";
    DTO_FIELD_INFO(extendFieldName4) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName4");
        info->required = true;
    }
    DTO_FIELD(String, extendField5) = "";
    DTO_FIELD_INFO(extendField5) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField5");
        info->required = true;
    }
    DTO_FIELD(String, extendFieldName5) = "";
    DTO_FIELD_INFO(extendFieldName5) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName5");
        info->required = true;
    }
    DTO_FIELD(String, extendField6) = "";
    DTO_FIELD_INFO(extendField6) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField6");
        info->required = true;
    }
    DTO_FIELD(String, extendFieldName6) = "";
    DTO_FIELD_INFO(extendFieldName6) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName6");
        info->required = true;
    }
    DTO_FIELD(String, extendField7) = "";
    DTO_FIELD_INFO(extendField7) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField7");
        info->required = true;
    }
    DTO_FIELD(String, extendFieldName7) = "";
    DTO_FIELD_INFO(extendFieldName7) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName7");
        info->required = true;
    }
    DTO_FIELD(String, extendField8) = "";
    DTO_FIELD_INFO(extendField8) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField8");
        info->required = true;
    }
    DTO_FIELD(String, extendFieldName8) = "";
    DTO_FIELD_INFO(extendFieldName8) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName8");
        info->required = true;
    }
    DTO_FIELD(String, extendField9) = "";
    DTO_FIELD_INFO(extendField9) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField9");
        info->required = true;
    }
    DTO_FIELD(String, extendFieldName9) = "";
    DTO_FIELD_INFO(extendFieldName9) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName9");
        info->required = true;
    }
    DTO_FIELD(String, extendField10) = "";
    DTO_FIELD_INFO(extendField10) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField10");
        info->required = true;
    }
    DTO_FIELD(String, extendFieldName10) = "";
    DTO_FIELD_INFO(extendFieldName10) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName10");
        info->required = true;
    }
};
class PendingApprovalPageDTO : public PageDTO<PendingApprovalDTO::Wrapper> {
    DTO_INIT(PendingApprovalPageDTO, PageDTO<PendingApprovalDTO::Wrapper>);
};
#include OATPP_CODEGEN_END(DTO)
