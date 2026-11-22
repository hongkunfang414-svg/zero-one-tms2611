#ifndef _DRIVER_QUERY_H_
#define _DRIVER_QUERY_H_

#include "oatpp/core/macro/codegen.hpp"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * 获取司机名称列表（条件+分页） - 入参
 * 表 t_driver（表名/字段已核对：driver_id / driver_name / enterprise_id）
 */
class DriverQuery : public oatpp::DTO {
    DTO_INIT(DriverQuery, DTO)

    // 司机名称，模糊匹配
    DTO_FIELD(String, driverName) = "";
    // 分页参数（默认值）
    DTO_FIELD(UInt64, pageIndex) = 1;
    DTO_FIELD(UInt64, pageSize) = 10;
};

#include OATPP_CODEGEN_END(DTO)
#endif
