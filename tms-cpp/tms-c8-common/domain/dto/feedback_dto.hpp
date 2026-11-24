#pragma once
#include "stdafx.h"
#include <algorithm>
#include <cctype>
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Feedback Submit DTO
 */
class FeedbackSubmitDTO : public oatpp::DTO {
    DTO_INIT(FeedbackSubmitDTO, DTO)
    DTO_FIELD(oatpp::String, content);
    DTO_FIELD(oatpp::String, attachment);

public:
    std::string validate() const
    {
        const std::string text = content ? content.getValue("") : "";
        if (text.empty() || std::all_of(text.begin(), text.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0;
        }))
        {
            return "feedback content is required";
        }
        if (text.size() > 500)
        {
            return "feedback content exceeds 500 characters";
        }
        if (attachment && attachment.getValue("").size() > 500)
        {
            return "feedback attachment exceeds 500 characters";
        }
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)

