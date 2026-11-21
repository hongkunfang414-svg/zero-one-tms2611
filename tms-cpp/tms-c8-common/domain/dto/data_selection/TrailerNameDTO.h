#pragma once

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"
#include OATPP_CODEGEN_BEGIN(DTO)
//一个挂车数据
class TrailerNameDTO : public oatpp::DTO {
    DTO_INIT(TrailerNameDTO, DTO);
	//挂车ID，唯一标识一个挂车，初始值1001
    DTO_FIELD(String, bracketId) = "1001";
    DTO_FIELD_INFO(bracketId) {
        info->description = ZH_WORDS_GETTER("data-selection.field.bracketId");
        info->required = true;
    }
	//挂车号，显示给用户看
    DTO_FIELD(String, bracketNo) = ZH_WORDS_GETTER("data-selection.mockData.trailerNo");
    DTO_FIELD_INFO(bracketNo) {
        info->description = ZH_WORDS_GETTER("data-selection.field.bracketNo");
        info->required = true;
    }
};
//一页数据
class TrailerNamePageDTO : public PageDTO<TrailerNameDTO::Wrapper> {
    DTO_INIT(TrailerNamePageDTO, PageDTO<TrailerNameDTO::Wrapper>);
};
#include OATPP_CODEGEN_END(DTO)
