#pragma once
#include "stdafx.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class AgreementQuery : public oatpp::DTO {
    DTO_INIT(AgreementQuery, DTO)
        DTO_FIELD(oatpp::String, type);

    AgreementQuery() {
        type = "user_agreement";
    }
};

#include OATPP_CODEGEN_END(DTO)
