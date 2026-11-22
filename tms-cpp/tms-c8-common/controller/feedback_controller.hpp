#pragma once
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
#ifndef _FEEDBACK_CONTROLLER_HPP_
#define _FEEDBACK_CONTROLLER_HPP_

#include "ApiHelper.h"
#include "CustomerAuthorizeHandler.h"
#include "ServerInfo.h"
#include "domain/dto/feedback_dto.hpp"
#include "domain/query/feedback_query.hpp"
#include "domain/vo/BaseJsonVO.h"
#include "domain/vo/feedback/FeedbackJsonVO.h"
#include "domain/vo/feedback/FeedbackPageJsonVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("feedback.tag")

class FeedbackController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(FeedbackController);

public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("feedback.submit.summary"),
        submitFeedback,
        StringJsonVO::Wrapper,
        API_TAG,
        info->addConsumes<FeedbackSubmitDTO::Wrapper>("application/json");
    );
    API_HANDLER_ENDPOINT_AUTH(
        API_M_POST,
        "/mine/add-feedback",
        submitFeedback,
        BODY_DTO(FeedbackSubmitDTO::Wrapper, dto),
        execSubmitFeedback(dto, authObject->getPayload()));

    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("feedback.query.summary"),
        queryFeedback,
        FeedbackPageJsonVO::Wrapper,
        API_TAG,
        API_DEF_ADD_QUERY_PARAMS(UInt64, "pageIndex", ZH_WORDS_GETTER("feedback.field.pageIndex"), 1, true);
        API_DEF_ADD_QUERY_PARAMS(UInt64, "pageSize", ZH_WORDS_GETTER("feedback.field.pageSize"), 10, true);
        API_DEF_ADD_QUERY_PARAMS(String, "searchWord", ZH_WORDS_GETTER("feedback.field.searchWord"), "加载", false);
        API_DEF_ADD_QUERY_PARAMS(String, "startDate", ZH_WORDS_GETTER("feedback.field.startDate"), "2026-11-01", false);
        API_DEF_ADD_QUERY_PARAMS(String, "endDate", ZH_WORDS_GETTER("feedback.field.endDate"), "2026-11-22", false);
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/admin/feedback/query-all",
        queryFeedback,
        FeedbackQuery,
        execQueryFeedback(query));

    API_DEF_ENDPOINT_INFO_QUERY_AUTH(
        ZH_WORDS_GETTER("feedback.detail.summary"),
        getFeedbackDetail,
        FeedbackDetailQuery,
        FeedbackJsonVO::Wrapper,
        API_TAG
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/admin/feedback/query-one",
        getFeedbackDetail,
        FeedbackDetailQuery,
        execGetFeedbackDetail(query));

private:
    StringJsonVO::Wrapper execSubmitFeedback(
        const FeedbackSubmitDTO::Wrapper& dto,
        const PayloadDTO& payload);
    FeedbackPageJsonVO::Wrapper execQueryFeedback(const FeedbackQuery::Wrapper& query);
    FeedbackJsonVO::Wrapper execGetFeedbackDetail(const FeedbackDetailQuery::Wrapper& query);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_FEEDBACK_CONTROLLER_HPP_
