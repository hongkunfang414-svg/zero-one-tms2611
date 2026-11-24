#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: C8
 @Date: 2026/11/21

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
#ifndef C8_PENDING_APPROVAL_D_T_O_H
#define C8_PENDING_APPROVAL_D_T_O_H


#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"
#include OATPP_CODEGEN_BEGIN(DTO)

class PendingApprovalDTO : public oatpp::DTO {
    DTO_INIT(PendingApprovalDTO, DTO);
    // 流程实例ID
    DTO_FIELD(String, instanceId) = "3001";
    DTO_FIELD_INFO(instanceId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.instanceId");
        info->required = true;
    }
    // 流程ID
    DTO_FIELD(String, flowId) = "301";
    DTO_FIELD_INFO(flowId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.flowId");
        info->required = true;
    }
    // 审核类型，0不限；1运单调度审核、2油卡充值审核、3付款审核、4收款审核
    DTO_FIELD(Int32, flowType) = 2;
    DTO_FIELD_INFO(flowType) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.flowType");
        info->required = true;
    }
    // 实例审批状态，待审批列表固定为2
    DTO_FIELD(Int32, auditStatus) = 2;
    DTO_FIELD_INFO(auditStatus) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.auditStatus");
        info->required = true;
    }
    // 申请人ID
    DTO_FIELD(String, initiatorId) = "101";
    DTO_FIELD_INFO(initiatorId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.initiatorId");
        info->required = true;
    }
    // 申请人名称
    DTO_FIELD(String, initiatorName) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.initiatorName");
    DTO_FIELD_INFO(initiatorName) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.initiatorName");
        info->required = true;
    }
    // 当前任务ID
    DTO_FIELD(String, currentTaskId) = "401";
    DTO_FIELD_INFO(currentTaskId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.currentTaskId");
        info->required = true;
    }
    // 当前任务名称
    DTO_FIELD(String, currentTaskName) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.currentTaskName");
    DTO_FIELD_INFO(currentTaskName) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.currentTaskName");
        info->required = true;
    }
    // 当前处理人
    DTO_FIELD(String, currentHandlerNames) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.currentHandlerNames");
    DTO_FIELD_INFO(currentHandlerNames) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.currentHandlerNames");
        info->required = true;
    }
    // 当前操作代码
    DTO_FIELD(String, currentOperateCode) = "NONE";
    DTO_FIELD_INFO(currentOperateCode) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.currentOperateCode");
        info->required = true;
    }
    // 业务主单ID
    DTO_FIELD(String, businessId) = "501";
    DTO_FIELD_INFO(businessId) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.businessId");
        info->required = true;
    }
    // 业务审核单号
    DTO_FIELD(String, businessCode) = "TYD202610220007";
    DTO_FIELD_INFO(businessCode) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.businessCode");
        info->required = true;
    }
    // 业务数据JSON字符串
    DTO_FIELD(String, businessData) = "{}";
    DTO_FIELD_INFO(businessData) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.businessData");
        info->required = true;
    }
    // 申请备注
    DTO_FIELD(String, remark) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.remark");
    DTO_FIELD_INFO(remark) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.remark");
        info->required = true;
    }
    // 创建时间
    DTO_FIELD(String, createTime) = "2026-10-26 21:50:47";
    DTO_FIELD_INFO(createTime) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.createTime");
        info->required = true;
    }
    // 完成时间，审核中为空
    DTO_FIELD(String, finishTime) = "";
    DTO_FIELD_INFO(finishTime) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.finishTime");
        info->required = false;
    }
    // 扩展值1
    DTO_FIELD(String, extendField1) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.value1");
    DTO_FIELD_INFO(extendField1) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField1");
        info->required = true;
    }
    // 扩展标签1
    DTO_FIELD(String, extendFieldName1) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.name1");
    DTO_FIELD_INFO(extendFieldName1) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName1");
        info->required = true;
    }
    // 扩展值2
    DTO_FIELD(String, extendField2) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.value2");
    DTO_FIELD_INFO(extendField2) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField2");
        info->required = true;
    }
    // 扩展标签2
    DTO_FIELD(String, extendFieldName2) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.name2");
    DTO_FIELD_INFO(extendFieldName2) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName2");
        info->required = true;
    }
    // 扩展值3
    DTO_FIELD(String, extendField3) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.value3");
    DTO_FIELD_INFO(extendField3) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField3");
        info->required = true;
    }
    // 扩展标签3
    DTO_FIELD(String, extendFieldName3) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.name3");
    DTO_FIELD_INFO(extendFieldName3) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName3");
        info->required = true;
    }
    // 扩展值4
    DTO_FIELD(String, extendField4) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.value4");
    DTO_FIELD_INFO(extendField4) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField4");
        info->required = true;
    }
    // 扩展标签4
    DTO_FIELD(String, extendFieldName4) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.name4");
    DTO_FIELD_INFO(extendFieldName4) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName4");
        info->required = true;
    }
    // 扩展值5
    DTO_FIELD(String, extendField5) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.value5");
    DTO_FIELD_INFO(extendField5) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField5");
        info->required = true;
    }
    // 扩展标签5
    DTO_FIELD(String, extendFieldName5) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.name5");
    DTO_FIELD_INFO(extendFieldName5) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName5");
        info->required = true;
    }
    // 扩展值6
    DTO_FIELD(String, extendField6) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.value6");
    DTO_FIELD_INFO(extendField6) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField6");
        info->required = true;
    }
    // 扩展标签6
    DTO_FIELD(String, extendFieldName6) = ZH_WORDS_GETTER("flow-approval.mockData.oilCard.name6");
    DTO_FIELD_INFO(extendFieldName6) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName6");
        info->required = true;
    }
    // 扩展值7
    DTO_FIELD(String, extendField7) = "";
    DTO_FIELD_INFO(extendField7) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField7");
        info->required = true;
    }
    // 扩展标签7
    DTO_FIELD(String, extendFieldName7) = "";
    DTO_FIELD_INFO(extendFieldName7) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName7");
        info->required = true;
    }
    // 扩展值8
    DTO_FIELD(String, extendField8) = "";
    DTO_FIELD_INFO(extendField8) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField8");
        info->required = true;
    }
    // 扩展标签8
    DTO_FIELD(String, extendFieldName8) = "";
    DTO_FIELD_INFO(extendFieldName8) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName8");
        info->required = true;
    }
    // 扩展值9
    DTO_FIELD(String, extendField9) = "";
    DTO_FIELD_INFO(extendField9) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField9");
        info->required = true;
    }
    // 扩展标签9
    DTO_FIELD(String, extendFieldName9) = "";
    DTO_FIELD_INFO(extendFieldName9) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName9");
        info->required = true;
    }
    // 扩展值10
    DTO_FIELD(String, extendField10) = "";
    DTO_FIELD_INFO(extendField10) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendField10");
        info->required = true;
    }
    // 扩展标签10
    DTO_FIELD(String, extendFieldName10) = "";
    DTO_FIELD_INFO(extendFieldName10) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.extendFieldName10");
        info->required = true;
    }

public:
    // 创建原型展示样例；仅用于接口文档和模拟响应，不执行数据查询。
    static Wrapper createExample(v_int32 type)
    {
        auto row = createShared();
        const char* keys[] = {"", "waybill", "oilCard", "payable", "receivable"};
        const char* ids[] = {"", "3002", "3001", "3003", "3004"};
        const char* flowIds[] = {"", "302", "301", "303", "304"};
        const char* taskIds[] = {"", "402", "401", "403", "404"};
        const char* businessIds[] = {"", "502", "501", "503", "504"};
        const char* codes[] = {"", "TYD202610220005", "TYD202610220007", "FK202610260001", "SK202610250001"};
        const char* times[] = {"", "2026-10-22 11:45:59", "2026-10-26 21:50:47", "2026-10-26 21:50:31", "2026-10-25 10:05:12"};
        const std::string prefix = std::string("flow-approval.mockData.") + keys[type] + ".";
        row->instanceId = ids[type];
        row->flowId = flowIds[type];
        row->flowType = type;
        row->initiatorId = type == 4 ? "102" : "101";
        row->currentTaskId = taskIds[type];
        row->businessId = businessIds[type];
        row->businessCode = codes[type];
        row->createTime = times[type];
        row->initiatorName = ZH_WORDS_GETTER(prefix + "initiatorName");
        row->currentTaskName = ZH_WORDS_GETTER(prefix + "currentTaskName");
        row->currentHandlerNames = ZH_WORDS_GETTER(prefix + "currentHandlerNames");
        row->remark = ZH_WORDS_GETTER(prefix + "remark");
        row->extendFieldName1 = ZH_WORDS_GETTER(prefix + "name1");
        row->extendField1 = ZH_WORDS_GETTER(prefix + "value1");
        row->extendFieldName2 = ZH_WORDS_GETTER(prefix + "name2");
        row->extendField2 = ZH_WORDS_GETTER(prefix + "value2");
        row->extendFieldName3 = ZH_WORDS_GETTER(prefix + "name3");
        row->extendField3 = ZH_WORDS_GETTER(prefix + "value3");
        row->extendFieldName4 = ZH_WORDS_GETTER(prefix + "name4");
        row->extendField4 = ZH_WORDS_GETTER(prefix + "value4");
        row->extendFieldName5 = ZH_WORDS_GETTER(prefix + "name5");
        row->extendField5 = ZH_WORDS_GETTER(prefix + "value5");
        row->extendFieldName6 = ZH_WORDS_GETTER(prefix + "name6");
        row->extendField6 = ZH_WORDS_GETTER(prefix + "value6");
        return row;
    }
};
class PendingApprovalPageDTO : public PageDTO<PendingApprovalDTO::Wrapper> {
    DTO_INIT(PendingApprovalPageDTO, PageDTO<PendingApprovalDTO::Wrapper>);
};
#include OATPP_CODEGEN_END(DTO)

#endif // C8_PENDING_APPROVAL_D_T_O_H
