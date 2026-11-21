#ifndef _VEHICLE_QUERY_H_
#define _VEHICLE_QUERY_H_

#include "oatpp/core/macro/codegen.hpp"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * 获取车辆名称列表（条件+分页） - 入参
 * 表 t_vehicle（表名/字段已核对参考系统库）
 */
class VehicleQuery : public oatpp::DTO {
    DTO_INIT(VehicleQuery, DTO)

    // 车牌号，模糊匹配；对应真实表字段 vehicle_number varchar(100)
    DTO_FIELD(String, vehicleNumber) = "";
    // 分页参数（默认值，UInt64 与框架 API_HANDLER_PAGE_PARAME 一致）
    DTO_FIELD(UInt64, pageIndex) = 1;
    DTO_FIELD(UInt64, pageSize) = 10;
};

#include OATPP_CODEGEN_END(DTO)
#endif
