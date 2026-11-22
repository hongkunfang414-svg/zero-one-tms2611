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
#include "feedback_controller.hpp"

#include "service/feedback/FeedbackService.h"

StringJsonVO::Wrapper FeedbackController::execSubmitFeedback(
    const FeedbackSubmitDTO::Wrapper& dto,
    const PayloadDTO& payload)
{
    auto result = StringJsonVO::createShared();
    if (!dto)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = "request body is required";
        return result;
    }

    const std::string error = dto->validate();
    if (!error.empty())
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = error;
        return result;
    }

    try
    {
        result->success(FeedbackService().submit(dto, payload));
    }
    catch (const std::invalid_argument& e)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = e.what();
    }
    catch (const std::runtime_error& e)
    {
        result->init(nullptr, RS_FAIL);
        result->message = e.what();
    }
    catch (const std::exception& e)
    {
        result->init(nullptr, RS_SERVER_ERROR);
        result->message = e.what();
    }
    return result;
}

FeedbackPageJsonVO::Wrapper FeedbackController::execQueryFeedback(
    const FeedbackQuery::Wrapper& query)
{
    auto result = FeedbackPageJsonVO::createShared();
    if (!query)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = "query is required";
        return result;
    }

    const std::string error = query->validate();
    if (!error.empty())
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = error;
        return result;
    }

    try
    {
        result->success(FeedbackService().query(query));
    }
    catch (const std::invalid_argument& e)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = e.what();
    }
    catch (const std::runtime_error& e)
    {
        result->init(nullptr, RS_FAIL);
        result->message = e.what();
    }
    catch (const std::exception& e)
    {
        result->init(nullptr, RS_SERVER_ERROR);
        result->message = e.what();
    }
    return result;
}

FeedbackJsonVO::Wrapper FeedbackController::execGetFeedbackDetail(
    const FeedbackDetailQuery::Wrapper& query)
{
    auto result = FeedbackJsonVO::createShared();
    if (!query)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = "query is required";
        return result;
    }

    const std::string error = query->validate();
    if (!error.empty())
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = error;
        return result;
    }

    try
    {
        result->success(FeedbackService().detail(
            static_cast<uint64_t>(query->feedbackId.getValue(0))));
    }
    catch (const std::invalid_argument& e)
    {
        result->init(nullptr, RS_PARAMS_INVALID);
        result->message = e.what();
    }
    catch (const std::runtime_error& e)
    {
        result->init(nullptr, RS_FAIL);
        result->message = e.what();
    }
    catch (const std::exception& e)
    {
        result->init(nullptr, RS_SERVER_ERROR);
        result->message = e.what();
    }
    return result;
}
