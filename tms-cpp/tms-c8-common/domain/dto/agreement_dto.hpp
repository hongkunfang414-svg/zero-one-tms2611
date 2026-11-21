#pragma once
#include "stdafx.h"
#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 *
 */
class AgreementAcceptDTO : public oatpp::DTO {
    DTO_INIT(AgreementAcceptDTO, DTO)
        DTO_FIELD(oatpp::String, type);
    DTO_FIELD(oatpp::String, version);

    AgreementAcceptDTO() {
        type = "privacy";
        version = "1.2";
    }
};

#include OATPP_CODEGEN_END(DTO)
