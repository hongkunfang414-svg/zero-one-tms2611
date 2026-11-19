#pragma once
#include "stdafx.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Feedback Submit DTO
 */
class FeedbackSubmitDTO : public oatpp::DTO {
    DTO_INIT(FeedbackSubmitDTO, DTO)
        DTO_FIELD(oatpp::String, content);
    DTO_FIELD(oatpp::Vector<oatpp::String>, imageUrlList);

    FeedbackSubmitDTO() {
        content = "App experience can be improved";
        imageUrlList = oatpp::Vector<oatpp::String>::createShared();
        imageUrlList->push_back("https://demo.com/001.jpg");
    }
};

/**
 * Feedback Status Update DTO
 */
class FeedbackStatusDTO : public oatpp::DTO {
    DTO_INIT(FeedbackStatusDTO, DTO)
        DTO_FIELD(oatpp::Int64, id);
    DTO_FIELD(oatpp::String, status);

    FeedbackStatusDTO() {
        id = 10001;
        status = "processing";
    }
};

#include OATPP_CODEGEN_END(DTO)

