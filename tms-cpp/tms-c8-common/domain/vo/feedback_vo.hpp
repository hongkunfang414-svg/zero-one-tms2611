#pragma once
#include "stdafx.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class FeedbackVO : public oatpp::DTO {
    DTO_INIT(FeedbackVO, DTO)
        DTO_FIELD(oatpp::Int64, id);
    DTO_FIELD(oatpp::Int64, userId);
    DTO_FIELD(oatpp::String, userName);
    DTO_FIELD(oatpp::String, content);
    DTO_FIELD(oatpp::Vector<oatpp::String>, imageUrlList);
    DTO_FIELD(oatpp::String, status);
    DTO_FIELD(oatpp::String, submitTime);

    FeedbackVO() {
        id = 10001;
        userId = 8820;
        userName = "Test User 01";
        content = "Pages load slowly, please fix";
        imageUrlList = oatpp::Vector<oatpp::String>::createShared();
        imageUrlList->push_back("https://demo.com/pic1.jpg");
        status = "pending";
        submitTime = "2026-01-01 12:00:00";
    }
};

#include OATPP_CODEGEN_END(DTO)
