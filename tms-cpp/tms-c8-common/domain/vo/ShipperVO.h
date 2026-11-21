#ifndef _SHIPPER_VO_H_
#define _SHIPPER_VO_H_

#include "oatpp/core/macro/codegen.hpp"
#include "domain/vo/JsonVO.h"
#include "domain/dto/PageDTO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * 货主项：ID + 名称
 */
class ShipperVO : public oatpp::DTO {
    DTO_INIT(ShipperVO, DTO)

    DTO_FIELD(Int64, shipperId);
    DTO_FIELD(String, consignor);

    ShipperVO() {
        shipperId = 1001;
        consignor = "ACME Logistics";
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif
