#pragma once
#include "stdafx.h"
#include <algorithm>
#include <cctype>
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Contact Customer Submit DTO
 */
class ContactCustomerSubmitDTO : public oatpp::DTO {
    DTO_INIT(ContactCustomerSubmitDTO, DTO)
    DTO_FIELD(oatpp::String, name);
    DTO_FIELD(oatpp::String, phone);
    DTO_FIELD(oatpp::String, content);

public:
    std::string validate() const
    {
        const std::string nameText = name ? name.getValue("") : "";
        if (nameText.empty() || std::all_of(nameText.begin(), nameText.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0;
        }))
        {
            return "contact name is required";
        }
        if (nameText.size() > 64)
        {
            return "contact name exceeds 64 characters";
        }

        const std::string phoneText = phone ? phone.getValue("") : "";
        if (phoneText.empty())
        {
            return "contact phone is required";
        }
        if (phoneText.size() > 32)
        {
            return "contact phone exceeds 32 characters";
        }
        if (!std::all_of(phoneText.begin(), phoneText.end(), [](unsigned char ch) {
            return std::isdigit(ch) != 0;
        }))
        {
            return "contact phone must be digits";
        }

        const std::string contentText = content ? content.getValue("") : "";
        if (contentText.empty() || std::all_of(contentText.begin(), contentText.end(), [](unsigned char ch) {
            return std::isspace(ch) != 0;
        }))
        {
            return "contact content is required";
        }
        if (contentText.size() > 500)
        {
            return "contact content exceeds 500 characters";
        }
        return "";
    }
};

#include OATPP_CODEGEN_END(DTO)
