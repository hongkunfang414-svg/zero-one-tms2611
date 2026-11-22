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

    // The object mapper is injected from the application component, so responses
    // are serialized with the configured mapper instead of a null one.
    static std::shared_ptr<FeedbackController> createShared(
        OATPP_COMPONENT(std::shared_ptr<oatpp::data::mapping::ObjectMapper>, objectMapper))
    {
        return std::make_shared<FeedbackController>(objectMapper);
    }

    ENDPOINT_INFO(submitFeedback) {
        info->summary = u8"\u63d0\u4ea4\u53cd\u9988";
        info->addConsumes<oatpp::Object<FeedbackSubmitDTO>>("application/json");
        info->addResponse<oatpp::Object<CommonResultVO>>(Status::CODE_200, "application/json");
    }
    ENDPOINT("POST", "/mine/add-feedback", submitFeedback,
        BODY_DTO(oatpp::Object<FeedbackSubmitDTO>, dto))
    {
        return createDtoResponse(Status::CODE_200, CommonResultVO::createShared());
    }

    ENDPOINT_INFO(listFeedback) {
        info->summary = u8"\u83b7\u53d6\u53cd\u9988\u5217\u8868\uff08\u7ba1\u7406\u5458\uff09";
        info->addResponse<oatpp::Vector<oatpp::Object<FeedbackVO>>>(Status::CODE_200, "application/json");
    }
    ENDPOINT("GET", "/admin/feedback/query-all", listFeedback,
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
        info->summary = u8"\u83b7\u53d6\u53cd\u9988\u8be6\u60c5";
        info->addResponse<oatpp::Object<FeedbackVO>>(Status::CODE_200, "application/json");
    }
    ENDPOINT("GET", "/admin/feedback/query-one", getFeedbackDetail,
        QUERY(oatpp::Int64, id))
    {
        return createDtoResponse(Status::CODE_200, FeedbackVO::createShared());
    }

    ENDPOINT_INFO(updateFeedbackStatus) {
        info->summary = u8"\u66f4\u65b0\u53cd\u9988\u72b6\u6001";
        info->addConsumes<oatpp::Object<FeedbackStatusDTO>>("application/json");
        info->addResponse<oatpp::Object<CommonResultVO>>(Status::CODE_200, "application/json");
    }
    ENDPOINT("PUT", "/admin/feedback/modify-status", updateFeedbackStatus,
        BODY_DTO(oatpp::Object<FeedbackStatusDTO>, dto))
    {
        return createDtoResponse(Status::CODE_200, CommonResultVO::createShared());
    }
};

#include OATPP_CODEGEN_END(ApiController)

