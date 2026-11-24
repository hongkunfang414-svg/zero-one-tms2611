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
#ifndef C8_FLEET_NAME_D_T_O_H
#define C8_FLEET_NAME_D_T_O_H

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

#endif // C8_FLEET_NAME_D_T_O_H
