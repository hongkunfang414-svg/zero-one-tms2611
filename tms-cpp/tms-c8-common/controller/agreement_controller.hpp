#pragma once
#include "stdafx.h"
#include "oatpp/web/server/api/ApiController.hpp"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/macro/component.hpp"
// Required for JSON object mapping
#include "oatpp/core/data/mapping/ObjectMapper.hpp"

#include "domain/dto/agreement_dto.hpp"
#include "domain/query/agreement_query.hpp"
#include "domain/vo/agreement_vo.hpp"
#include "domain/vo/common_result_vo.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class AgreementController : public oatpp::web::server::api::ApiController {
public:
    explicit AgreementController(const std::shared_ptr<oatpp::data::mapping::ObjectMapper>& objectMapper)
        : oatpp::web::server::api::ApiController(objectMapper)
    {}

    inline static std::shared_ptr<oatpp::data::mapping::ObjectMapper> s_objectMapper;

    static std::shared_ptr<AgreementController> createShared()
    {
        return std::make_shared<AgreementController>(s_objectMapper);
    }

    ENDPOINT_INFO(getAgreement) {
        info->summary = u8"\u83b7\u53d6\u534f\u8bae\u5185\u5bb9";
        info->addResponse<oatpp::Object<AgreementVO>>(Status::CODE_200, "application/json");
    }
    ENDPOINT("GET", "/api/user/agreement/get", getAgreement,
        QUERY(oatpp::String, type))
    {
        return createDtoResponse(Status::CODE_200, AgreementVO::createShared());
    }

    ENDPOINT_INFO(acceptAgreement) {
        info->summary = u8"\u8bb0\u5f55\u534f\u8bae\u63a5\u53d7";
        info->addConsumes<oatpp::Object<AgreementAcceptDTO>>("application/json");
        info->addResponse<oatpp::Object<CommonResultVO>>(Status::CODE_200, "application/json");
    }
    ENDPOINT("POST", "/api/user/agreement/accept", acceptAgreement,
        BODY_DTO(oatpp::Object<AgreementAcceptDTO>, dto))
    {
        return createDtoResponse(Status::CODE_200, CommonResultVO::createShared());
    }
};

#include OATPP_CODEGEN_END(ApiController)
