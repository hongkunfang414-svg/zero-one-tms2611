#pragma once
#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class FleetNameDTO : public oatpp::DTO {
    DTO_INIT(FleetNameDTO, DTO);

    // 车队ID，唯一标识；前端选中后回传这个值
    DTO_FIELD(String, fleetId) = "2001";
    DTO_FIELD_INFO(fleetId) {
        info->description = ZH_WORDS_GETTER("data-selection.field.fleetId");
        info->required = true;
    }

    // 车队名称，显示给用户看
    DTO_FIELD(String, fleetName) = ZH_WORDS_GETTER("data-selection.mockData.fleetName");
    DTO_FIELD_INFO(fleetName) {
        info->description = ZH_WORDS_GETTER("data-selection.field.fleetName");
        info->required = true;
    }
};

// 一页数据：rows 里装 FleetNameDTO
class FleetNamePageDTO : public PageDTO<FleetNameDTO::Wrapper> {
    DTO_INIT(FleetNamePageDTO, PageDTO<FleetNameDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)
