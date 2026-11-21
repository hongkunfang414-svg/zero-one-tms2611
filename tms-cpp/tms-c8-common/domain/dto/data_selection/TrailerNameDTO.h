#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: C8
 @Date: 2026/11/21

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

      https://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
*/
#ifndef C8_TRAILER_NAME_D_T_O_H
#define C8_TRAILER_NAME_D_T_O_H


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

#endif // C8_TRAILER_NAME_D_T_O_H
