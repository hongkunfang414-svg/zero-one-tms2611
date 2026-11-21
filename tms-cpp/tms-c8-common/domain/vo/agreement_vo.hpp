#pragma once
#include "stdafx.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class AgreementVO : public oatpp::DTO {
    DTO_INIT(AgreementVO, DTO)
        DTO_FIELD(oatpp::String, type);
    DTO_FIELD(oatpp::String, version);
    DTO_FIELD(oatpp::String, content);

    AgreementVO() {
        type = "user_agreement";
        version = "1.2";
        content = "<h1>User Agreement</h1><p>This is the rich text content...</p>";
    }
};

#include OATPP_CODEGEN_END(DTO)
