/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/24 19:05:50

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
#include "FlowApprovalService.h"
#include "dao/flow_approval/FlowInstanceDAO.h"
#include "Macros.h"

#include <algorithm>
#include <charconv>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace {
constexpr int32_t PROCESSING = 2;
constexpr int32_t APPROVED = 3;
constexpr int32_t REJECTED = 4;
constexpr int32_t COPIED = 5;
constexpr int32_t APPROVAL_TASK = 2;
constexpr int32_t COPY_TASK = 4;
constexpr int32_t OIL_CARD_RECHARGE = 2;

class ApprovalTransaction
{
public:
    explicit ApprovalTransaction(SqlSession& session) : connection_(session.getConnection())
    {
        if (!connection_)
        {
            throw std::runtime_error("Database connection is unavailable");
        }
        connection_->setAutoCommit(false);
    }

    ~ApprovalTransaction()
    {
        try
        {
            if (!committed_)
            {
                connection_->rollback();
            }
            connection_->setAutoCommit(true);
        }
        catch (const std::exception& error)
        {
            std::cerr << "Approval transaction cleanup failed: " << error.what() << '\n';
        }
    }

    void commit()
    {
        connection_->commit();
        committed_ = true;
    }

private:
    sql::Connection* connection_;
    bool committed_ = false;
};

std::vector<int64_t> parseHandlers(std::string_view handlers)
{
    std::vector<int64_t> ids;
    while (!handlers.empty())
    {
        const auto comma = handlers.find(',');
        const auto token = handlers.substr(0, comma);
        int64_t id = 0;
        const auto end = token.data() + token.size();
        const auto parsed = std::from_chars(token.data(), end, id);
        if (parsed.ec != std::errc{} || parsed.ptr != end || id <= 0 ||
            (token.size() > 1 && token.front() == '0'))
        {
            throw std::runtime_error("Invalid task handler list");
        }

        if (std::find(ids.begin(), ids.end(), id) == ids.end())
        {
            ids.push_back(id);
        }
        if (comma == std::string_view::npos)
        {
            break;
        }
        handlers.remove_prefix(comma + 1);
    }
    return ids;
}

bool hasHandler(const std::string& handlers, int64_t employeeId)
{
    const auto ids = parseHandlers(handlers);
    return std::find(ids.begin(), ids.end(), employeeId) != ids.end();
}

void recordDecision(FlowInstanceDAO& dao, FlowInstanceTaskRecordDO& record,
    const FlowInstanceTaskDO& task, int64_t employeeId, int32_t status,
    const std::string& remark)
{
    record.setTaskId(task.getTaskId());
    record.setHandler(employeeId);
    record.setAuditStatus(status);
    record.setAuditRemark(remark);
    dao.insertAuditRecord(record);
}
}

PendingApprovalPageDTO::Wrapper FlowApprovalService::listPending(
    const PendingApprovalQuery::Wrapper& query,
    int64_t enterpriseId, const std::string& employeeId)
{
    auto page = PendingApprovalPageDTO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->rows = oatpp::List<PendingApprovalDTO::Wrapper>::createShared();

    FlowInstanceDAO dao;
    const auto total = dao.countPending(query, enterpriseId, employeeId);
    page->total = static_cast<int64_t>(total);
    page->calcPages();
    if (page->pageIndex.getValue(1) > static_cast<uint64_t>(page->pages.getValue(0)))
    {
        return page;
    }

    for (const auto& row : dao.selectPendingWithPage(query, enterpriseId, employeeId))
    {
        auto dto = PendingApprovalDTO::createShared();
        const auto& instance = row.instance;
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, instance,
            instanceId, InstanceId, flowId, FlowId, flowType, FlowType,
            auditStatus, AuditStatus, initiatorId, InitiatorId,
            currentTaskId, CurrentTaskId, currentTaskName, CurrentTaskName,
            currentHandlerNames, CurrentHandlerNames, currentOperateCode, CurrentOperateCode,
            businessId, BusinessId, businessCode, BusinessCode, businessData, BusinessData,
            remark, Remark, createTime, CreateTime, finishTime, FinishTime);
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, instance,
            extendField1, ExtendField1, extendFieldName1, ExtendFieldName1,
            extendField2, ExtendField2, extendFieldName2, ExtendFieldName2,
            extendField3, ExtendField3, extendFieldName3, ExtendFieldName3,
            extendField4, ExtendField4, extendFieldName4, ExtendFieldName4,
            extendField5, ExtendField5, extendFieldName5, ExtendFieldName5,
            extendField6, ExtendField6, extendFieldName6, ExtendFieldName6,
            extendField7, ExtendField7, extendFieldName7, ExtendFieldName7,
            extendField8, ExtendField8, extendFieldName8, ExtendFieldName8,
            extendField9, ExtendField9, extendFieldName9, ExtendFieldName9,
            extendField10, ExtendField10, extendFieldName10, ExtendFieldName10);
        dto->initiatorName = row.initiatorName;
        page->addData(dto);
    }
    return page;
}

ApprovalAuditOutcome FlowApprovalService::audit(
    int64_t instanceId, int64_t enterpriseId, int64_t employeeId,
    int64_t expectedTaskId, int32_t decision, const std::string& remark)
{
    FlowInstanceDAO dao;
    ApprovalTransaction transaction(*dao.getSqlSession());
    const auto instance = dao.lockInstance(instanceId, enterpriseId);
    if (!instance)
    {
        return ApprovalAuditOutcome::notFound;
    }
    if (instance->getAuditStatus() != PROCESSING || instance->getFinishTimePtr())
    {
        return ApprovalAuditOutcome::conflict;
    }
    if (!hasHandler(instance->getCurrentHandlers(), employeeId))
    {
        return ApprovalAuditOutcome::forbidden;
    }

    const int64_t currentTaskId = std::stoll(instance->getCurrentTaskId());
    if (expectedTaskId != currentTaskId)
    {
        return ApprovalAuditOutcome::conflict;
    }
    const int64_t flowId = std::stoll(instance->getFlowId());
    const int64_t initiatorId = std::stoll(instance->getInitiatorId());
    const auto tasks = dao.lockTasks(instanceId, enterpriseId, flowId);
    const auto finish = [&](int32_t status) {
        const auto businessId = instance->getBusinessIdPtr();
        if (instance->getFlowType() == OIL_CARD_RECHARGE && businessId && *businessId != "0" &&
            !dao.writeLinkedRechargeResult(instanceId, enterpriseId, std::stoll(*businessId), status))
        {
            return ApprovalAuditOutcome::conflict;
        }
        dao.finishInstance(instanceId, status);
        if (status == REJECTED)
        {
            dao.addRejectedWaitHandle(initiatorId, instance->getFlowType());
        }
        transaction.commit();
        return ApprovalAuditOutcome::saved;
    };
    const auto current = std::find_if(tasks.begin(), tasks.end(), [&](const auto& task) {
        return task->getTaskId() == currentTaskId && task->getHandleFlag() == 0;
    });
    if (current == tasks.end() || (*current)->getTaskType() != APPROVAL_TASK)
    {
        return ApprovalAuditOutcome::conflict;
    }
    if (!hasHandler((*current)->getHandlers(), employeeId))
    {
        return ApprovalAuditOutcome::forbidden;
    }

    FlowInstanceTaskRecordDO record;
    record.setInstanceId(instanceId);
    record.setFlowId(flowId);
    record.setEnterpriseId(enterpriseId);
    dao.finishTask((*current)->getInstanceTaskId(), decision, remark);
    recordDecision(dao, record, **current, employeeId, decision, remark);

    if (decision == REJECTED)
    {
        return finish(REJECTED);
    }

    for (auto next = std::next(current); next != tasks.end(); ++next)
    {
        const auto& task = **next;
        if (task.getHandleFlag() != 0)
        {
            continue;
        }
        if (task.getTaskType() == COPY_TASK)
        {
            dao.finishTask(task.getInstanceTaskId(), COPIED, "");
            for (const auto handler : parseHandlers(task.getHandlers()))
            {
                recordDecision(dao, record, task, handler, COPIED, "");
            }
            continue;
        }
        if (task.getTaskType() != APPROVAL_TASK)
        {
            return ApprovalAuditOutcome::conflict;
        }
        if (task.getOperateCode().empty() && hasHandler(task.getHandlers(), initiatorId))
        {
            dao.finishTask(task.getInstanceTaskId(), APPROVED, "");
            recordDecision(dao, record, task, initiatorId, APPROVED, "");
            continue;
        }
        if (parseHandlers(task.getHandlers()).empty())
        {
            return ApprovalAuditOutcome::conflict;
        }

        dao.moveToTask(instanceId, task);
        transaction.commit();
        return ApprovalAuditOutcome::saved;
    }

    return finish(APPROVED);
}
