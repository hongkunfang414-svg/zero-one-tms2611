#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/21

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef HOME_CAROUSEL_LIST_VO_H
#define HOME_CAROUSEL_LIST_VO_H

#include "../../dto/home/CarouselListItemDTO.h"
#include "domain/vo/JsonVO.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CarouselListJsonVO : public JsonVO<CarouselListDTO::Wrapper>
{
    DTO_INIT(CarouselListJsonVO, JsonVO<CarouselListDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // HOME_CAROUSEL_LIST_VO_H
