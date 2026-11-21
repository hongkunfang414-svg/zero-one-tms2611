#pragma once
#include "stdafx.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class FeedbackQuery : public oatpp::DTO {
    DTO_INIT(FeedbackQuery, DTO)
        DTO_FIELD(oatpp::Int32, pageNum);
    DTO_FIELD(oatpp::Int32, pageSize);
    DTO_FIELD(oatpp::String, userName);
    DTO_FIELD(oatpp::String, status);
    DTO_FIELD(oatpp::String, submitTimeStart);
    DTO_FIELD(oatpp::String, submitTimeEnd);

    FeedbackQuery() {
        pageNum = 1;
        pageSize = 20;
        userName = "";
        status = "";
        submitTimeStart = "";
        submitTimeEnd = "";
    }
};

#include OATPP_CODEGEN_END(DTO)
