#ifndef _VEHICLE_VO_H_
#define _VEHICLE_VO_H_

#include "oatpp/core/macro/codegen.hpp"
#include "domain/vo/JsonVO.h"
#include "domain/dto/PageDTO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * 车辆项：ID + 车牌号
 * 对应真实表 t_vehicle 字段：vehicle_id / vehicle_number
 */
class VehicleVO : public oatpp::DTO {
    DTO_INIT(VehicleVO, DTO)

    DTO_FIELD(Int64, vehicleId);
    DTO_FIELD(String, vehicleNumber);

    VehicleVO() {
        vehicleId = 3001;
        vehicleNumber = "JING-A12345";
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif
