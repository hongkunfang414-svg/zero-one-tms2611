#ifndef _SHIPPER_QUERY_H_
#define _SHIPPER_QUERY_H_

#include "oatpp/core/macro/codegen.hpp"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * 获取货主名称列表（条件+分页） - 入参
 * 表 t_shipper  consignor
 */
class ShipperQuery : public oatpp::DTO {
    DTO_INIT(ShipperQuery, DTO)

    // 货主名称，模糊匹配
    DTO_FIELD(String, consignor) = "";
    // 分页参数（默认值）
    DTO_FIELD(UInt64, pageIndex) = 1;
    DTO_FIELD(UInt64, pageSize) = 10;
};

#include OATPP_CODEGEN_END(DTO)
#endif
