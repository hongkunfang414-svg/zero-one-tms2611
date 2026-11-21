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
#ifndef C8_PENDING_APPROVAL_QUERY_H
#define C8_PENDING_APPROVAL_QUERY_H


#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"
#include OATPP_CODEGEN_BEGIN(DTO)
class PendingApprovalQuery : public PageQuery {
    DTO_INIT(PendingApprovalQuery, PageQuery);
    // 关键字，默认不限，最多200字符
    DTO_FIELD(String, searchWord) = "";
    DTO_FIELD_INFO(searchWord) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.searchWord");
        info->required = false;
    }
    // 审核类型，0不限；1运单调度审核、2油卡充值审核、3付款审核、4收款审核
    DTO_FIELD(Int32, flowType) = 0;
    DTO_FIELD_INFO(flowType) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.flowType");
        info->required = false;
    }
    // 申请开始日期，YYYY-MM-DD，默认不限
    DTO_FIELD(String, submitStartDate) = "";
    DTO_FIELD_INFO(submitStartDate) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.submitStartDate");
        info->required = false;
    }
    // 申请结束日期，YYYY-MM-DD，默认不限
    DTO_FIELD(String, submitEndDate) = "";
    DTO_FIELD_INFO(submitEndDate) {
        info->description = ZH_WORDS_GETTER("flow-approval.field.submitEndDate");
        info->required = false;
    }
};
#include OATPP_CODEGEN_END(DTO)

#endif // C8_PENDING_APPROVAL_QUERY_H
