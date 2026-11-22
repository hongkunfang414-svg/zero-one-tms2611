#ifndef _AREA_VO_H_
#define _AREA_VO_H_

#include "oatpp/core/macro/codegen.hpp"
#include "domain/vo/JsonVO.h"
#include "domain/dto/PageDTO.h"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

/*
 * 地区项：编码 + 名称 + 子级个数（脑图明确要"子级个数"）
 */
class AreaVO : public oatpp::DTO {
    DTO_INIT(AreaVO, DTO)

    DTO_FIELD(String, areaCode);
    DTO_FIELD(String, areaName);
    DTO_FIELD(Int32, subCount);

    // 无参构造给示例值（工单推荐：响应示例值）
    AreaVO() {
        areaCode = "110000";
        areaName = "Beijing";
        subCount = 16;
    }
};

#include OATPP_CODEGEN_END(DTO)
#endif
