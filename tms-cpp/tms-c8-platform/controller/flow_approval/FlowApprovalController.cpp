/*
 Copyright Zero One Star. All rights reserved.

 @Author: C8 interface contract draft
 @Date: 2026/11/20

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
#include "stdafx.h"
#include "FlowApprovalController.h"
#include "ContractValidation.h"
#include <limits>
#include <vector>

PendingApprovalPageJsonVO::Wrapper FlowApprovalController::execQueryPending(const PendingApprovalQuery::Wrapper& query)
{
    OATPP_ASSERT_HTTP(query->pageIndex >= 1 && query->pageIndex <= 1000000000 &&
        query->pageSize >= 1 && query->pageSize <= 100, Status::CODE_400, "invalid pagination");
    const std::string keyword = query->searchWord.getValue("");
    const std::string startDate = query->submitStartDate.getValue("");
    const std::string endDate = query->submitEndDate.getValue("");
    OATPP_ASSERT_HTTP(c8contract::textLength(keyword) <= 200, Status::CODE_400, "searchWord is too long");
    OATPP_ASSERT_HTTP(query->flowType >= 0 && query->flowType <= 4, Status::CODE_400, "flowType must be 0..4");
    OATPP_ASSERT_HTTP(c8contract::validDate(startDate) && c8contract::validDate(endDate),
        Status::CODE_400, "dates must be valid YYYY-MM-DD values");
    OATPP_ASSERT_HTTP(startDate.empty() || endDate.empty() || startDate <= endDate,
        Status::CODE_400, "submitStartDate must not exceed submitEndDate");
    std::vector<PendingApprovalDTO::Wrapper> rows;
    // The fixture represents the current employee's pending tasks only.
    // No database, authorization scope query, or workflow transition is executed here.
    for (int i = 0; i < 3; ++i) {
        auto row = PendingApprovalDTO::createShared();
        row->instanceId = std::to_string(3001 + i);
        const int types[] = {2, 1, 3};
        const char* codes[] = {"OIL202611200001", "WAY202611200002", "PAY202611200003"};
        const std::string remarks[] = {
            ZH_WORDS_GETTER("flow-approval.mockData.oilCardRemark"),
            ZH_WORDS_GETTER("flow-approval.mockData.waybillRemark"),
            ZH_WORDS_GETTER("flow-approval.mockData.payableRemark")
        };
        row->businessCode = codes[i];
        row->remark = remarks[i];
        row->flowType = types[i];
        const std::string text = row->businessCode.getValue("") + " " + row->remark.getValue("") + " " +
            row->initiatorName.getValue("") + " " + row->currentHandlerNames.getValue("");
        if (text.find(keyword) == std::string::npos) continue;
        if (query->flowType != 0 && query->flowType != row->flowType) continue;
        const std::string submitDate = row->createTime->substr(0, 10);
        if (!startDate.empty() && submitDate < startDate) continue;
        if (!endDate.empty() && submitDate > endDate) continue;
        rows.push_back(row);
    }
    auto page = PendingApprovalPageDTO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->total = static_cast<v_int64>(rows.size());
    page->calcPages();
    page->rows = {};
    const auto first = (page->pageIndex.getValue(1) - 1) * page->pageSize.getValue(10);
    for (auto i = first; i < rows.size() && i - first < page->pageSize.getValue(10); ++i) page->rows->push_back(rows[i]);
    auto result = PendingApprovalPageJsonVO::createShared();
    result->success(page);
    result->message = ZH_WORDS_GETTER("flow-approval.mock");
    return result;
}

ApprovalAuditJsonVO::Wrapper FlowApprovalController::execAudit(const ApprovalAuditDTO::Wrapper& dto)
{
    OATPP_ASSERT_HTTP(dto && dto->instanceId && dto->auditStatus, Status::CODE_400, "instanceId and auditStatus are required");
    const std::string id = dto->instanceId.getValue("");
    OATPP_ASSERT_HTTP(!id.empty() && id.size() <= 19 && id[0] >= '1' && id[0] <= '9' &&
        std::all_of(id.begin(), id.end(), [](unsigned char c) { return c >= '0' && c <= '9'; }),
        Status::CODE_400, "instanceId must be a positive decimal bigint string without leading zeroes");
    OATPP_ASSERT_HTTP(id.size() < 19 || id <= "9223372036854775807", Status::CODE_400, "instanceId exceeds signed bigint");
    OATPP_ASSERT_HTTP(dto->auditStatus == 3 || dto->auditStatus == 4, Status::CODE_400, "auditStatus must be 3 or 4");
    const std::string remark = dto->auditRemark.getValue("");
    OATPP_ASSERT_HTTP(c8contract::textLength(remark) <= 500, Status::CODE_400, "auditRemark is too long");
    // Rejection reasons are mandatory in this draft contract.
    OATPP_ASSERT_HTTP(dto->auditStatus != 4 || std::any_of(remark.begin(), remark.end(),
        [](unsigned char c) { return !std::isspace(c); }), Status::CODE_400, "auditRemark is required for rejection");
    if (dto->extData && !dto->extData->empty()) {
        try {
            auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared();
            auto extra = mapper->readFromString<oatpp::Fields<oatpp::Any>>(dto->extData);
            OATPP_ASSERT_HTTP(extra, Status::CODE_400, "extData must be a JSON object string");
        } catch (const oatpp::parser::ParsingError&) {
            throw oatpp::web::protocol::http::HttpError(Status::CODE_400, "extData must be a JSON object string");
        }
    }
    auto data = ApprovalAuditResultDTO::createShared();
    data->instanceId = dto->instanceId;
    data->submittedAuditStatus = dto->auditStatus;
    data->persisted = false;
    auto result = ApprovalAuditJsonVO::createShared();
    result->success(data);
    result->message = ZH_WORDS_GETTER("flow-approval.audit.mock");
    return result;
}
