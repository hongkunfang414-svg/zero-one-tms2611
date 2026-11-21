#ifndef _AREA_QUERY_H_
#define _AREA_QUERY_H_

#include "oatpp/core/macro/codegen.hpp"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * 获取指定地区子级地区名称列表 - 入参
 * 表 t_area  parent_code / area_name
 */
class AreaQuery : public oatpp::DTO {
    DTO_INIT(AreaQuery, DTO)

    // 父级编码；传 0 表示获取所有顶级地区
    DTO_FIELD(String, parentCode) = "0";
    // 地区名称，可选，模糊匹配
    DTO_FIELD(String, areaName) = "";
};

#include OATPP_CODEGEN_END(DTO)
#endif
