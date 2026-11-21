#ifndef _DRIVER_VO_H_
#define _DRIVER_VO_H_

#include "oatpp/core/macro/codegen.hpp"
#include "domain/vo/JsonVO.h"
#include "domain/dto/PageDTO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * 司机项：ID + 名称
 */
class DriverVO : public oatpp::DTO {
    DTO_INIT(DriverVO, DTO)

    DTO_FIELD(Int64, driverId);
    DTO_FIELD(String, driverName);

    DriverVO() {
        driverId = 2001;
        driverName = "John Smith";
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif
