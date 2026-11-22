/*
 Copyright Zero One Star. All rights reserved.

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
#include "FeedbackService.h"

#include "dao/feedback/FeedbackDAO.h"
#include "SimpleDateTimeFormat.h"

#include <atomic>
#include <chrono>

namespace
{
    uint64_t nextFeedbackId()
    {
        static std::atomic<uint64_t> sequence{0};
        const uint64_t timestamp = static_cast<uint64_t>(
            std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count());
        const uint64_t suffix = sequence.fetch_add(1) & 0xFFFFF;
        return (timestamp << 20) | suffix;
    }

    uint64_t parseUserId(const std::string& userId)
    {
        if (userId.empty())
        {
            throw std::invalid_argument("user id is missing");
        }
        try
        {
            std::size_t parsed = 0;
            const uint64_t value = std::stoull(userId, &parsed);
            if (parsed != userId.size() || value == 0)
            {
                throw std::invalid_argument("user id is invalid");
            }
            return value;
        }
        catch (const std::invalid_argument&)
        {
            throw;
        }
        catch (const std::out_of_range&)
        {
            throw std::invalid_argument("user id is invalid");
        }
    }

    FeedbackVO::Wrapper toFeedbackVO(const PtrFeedbackDO& data)
    {
        auto vo = FeedbackVO::createShared();
        vo->feedbackId = oatpp::Int64(static_cast<v_int64>(data->getFeedbackId()));
        vo->content = data->getFeedbackContent();
        if (data->getFeedbackAttachmentPtr())
        {
            vo->attachment = data->getFeedbackAttachment();
        }
        vo->userId = oatpp::Int64(static_cast<v_int64>(data->getCreateUserId()));
        vo->userName = data->getCreateUserName();
        vo->departmentId = oatpp::Int64(static_cast<v_int64>(data->getDepartmentId()));
        if (data->getDepartmentNamePtr())
        {
            vo->departmentName = data->getDepartmentName();
        }
        vo->userType = oatpp::Int32(static_cast<v_int32>(data->getCreateUserType()));
        vo->userTypeDesc = data->getCreateUserTypeDesc();
        vo->createTime = data->getCreateTime();
        vo->updateTime = data->getUpdateTime();
        return vo;
    }
}

std::string FeedbackService::submit(const FeedbackSubmitDTO::Wrapper& dto, const PayloadDTO& payload)
{
    const std::string error = dto->validate();
    if (!error.empty())
    {
        throw std::invalid_argument(error);
    }

    const uint64_t userId = parseUserId(payload.getId());
    FeedbackDAO dao;
    const uint64_t departmentId =
        payload.getUserType() == 1 ? dao.selectDepartmentIdByUserId(userId) : 0;
    if (payload.getUserType() == 1 && departmentId == 0)
    {
        throw std::runtime_error("employee department was not found");
    }

    FeedbackDO data;
    data.setFeedbackContent(dto->content.getValue(""));
    if (dto->attachment && !dto->attachment.getValue("").empty())
    {
        data.setFeedbackAttachment(dto->attachment.getValue(""));
    }
    data.setCreateUserId(userId);
    data.setCreateUserName(payload.getUsername());
    data.setDepartmentId(departmentId);
    data.setCreateUserType(payload.getUserType());
    data.setCreateUserTypeDesc(payload.getUserTypeDesc());

    const std::string now = SimpleDateTimeFormat::format();
    data.setFeedbackId(nextFeedbackId());
    data.setCreateTime(now);
    data.setUpdateTime(now);

    if (dao.insert(data) != 1)
    {
        throw std::runtime_error("feedback insert failed");
    }
    return std::to_string(data.getFeedbackId());
}

FeedbackPageDTO::Wrapper FeedbackService::query(const FeedbackQuery::Wrapper& query)
{
    const std::string error = query->validate();
    if (!error.empty())
    {
        throw std::invalid_argument(error);
    }

    auto page = FeedbackPageDTO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;

    FeedbackDAO dao;
    const uint64_t total = dao.count(query);
    page->total = oatpp::Int64(static_cast<v_int64>(total));
    page->calcPages();
    if (total == 0)
    {
        return page;
    }

    for (const auto& item : dao.selectWithPage(query))
    {
        page->rows->push_back(toFeedbackVO(item));
    }
    return page;
}

FeedbackVO::Wrapper FeedbackService::detail(uint64_t feedbackId)
{
    if (feedbackId == 0)
    {
        throw std::invalid_argument("feedbackId must be greater than 0");
    }

    FeedbackDAO dao;
    const auto data = dao.selectById(feedbackId);
    if (!data)
    {
        throw std::runtime_error("feedback was not found");
    }
    return toFeedbackVO(data);
}
