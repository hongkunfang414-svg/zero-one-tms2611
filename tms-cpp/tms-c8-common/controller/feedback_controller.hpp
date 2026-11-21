#pragma once
#include "stdafx.h"
#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"
#include "oatpp/core/data/mapping/ObjectMapper.hpp"

#include "domain/dto/feedback_dto.hpp"
#include "domain/query/feedback_query.hpp"
#include "domain/vo/feedback_vo.hpp"
#include "domain/vo/common_result_vo.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class FeedbackController : public oatpp::web::server::api::ApiController {
public:
    explicit FeedbackController(const std::shared_ptr<oatpp::data::mapping::ObjectMapper>& objectMapper)
        : oatpp::web::server::api::ApiController(objectMapper)
    {}

    inline static std::shared_ptr<oatpp::data::mapping::ObjectMapper> s_objectMapper;

    static std::shared_ptr<FeedbackController> createShared()
    {
        return std::make_shared<FeedbackController>(s_objectMapper);
    }

    ENDPOINT_INFO(submitFeedback) {
        info->summary = "Submit feedback";
        info->addConsumes<oatpp::Object<FeedbackSubmitDTO>>("application/json");
        info->addResponse<oatpp::Object<CommonResultVO>>(Status::CODE_200, "application/json");
    }
    ENDPOINT("POST", "/api/user/feedback/submit", submitFeedback,
        BODY_DTO(oatpp::Object<FeedbackSubmitDTO>, dto))
    {
        return createDtoResponse(Status::CODE_200, CommonResultVO::createShared());
    }

    ENDPOINT_INFO(listFeedback) {
        info->summary = "List feedback (Admin)";
        info->addResponse<oatpp::Vector<oatpp::Object<FeedbackVO>>>(Status::CODE_200, "application/json");
    }
    ENDPOINT("GET", "/api/admin/feedback/list", listFeedback,
        QUERY(oatpp::Int32, pageNum),
        QUERY(oatpp::Int32, pageSize),
        QUERY(oatpp::String, userName),
        QUERY(oatpp::String, status),
        QUERY(oatpp::String, submitTimeStart))
    {
        auto list = oatpp::Vector<oatpp::Object<FeedbackVO>>::createShared();
        return createDtoResponse(Status::CODE_200, list);
    }

    ENDPOINT_INFO(getFeedbackDetail) {
        info->summary = "Get feedback detail";
        info->addResponse<oatpp::Object<FeedbackVO>>(Status::CODE_200, "application/json");
    }
    ENDPOINT("GET", "/api/admin/feedback/detail", getFeedbackDetail,
        QUERY(oatpp::Int64, id))
    {
        return createDtoResponse(Status::CODE_200, FeedbackVO::createShared());
    }

    ENDPOINT_INFO(updateFeedbackStatus) {
        info->summary = "Update feedback status";
        info->addConsumes<oatpp::Object<FeedbackStatusDTO>>("application/json");
        info->addResponse<oatpp::Object<CommonResultVO>>(Status::CODE_200, "application/json");
    }
    ENDPOINT("PUT", "/api/admin/feedback/status", updateFeedbackStatus,
        BODY_DTO(oatpp::Object<FeedbackStatusDTO>, dto))
    {
        return createDtoResponse(Status::CODE_200, CommonResultVO::createShared());
    }
};

#include OATPP_CODEGEN_END(ApiController)

