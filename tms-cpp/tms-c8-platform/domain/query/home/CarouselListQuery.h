#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/21

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef HOME_CAROUSEL_LIST_QUERY_H
#define HOME_CAROUSEL_LIST_QUERY_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CarouselListQuery : public oatpp::DTO
{
    DTO_INIT(CarouselListQuery, DTO);

    DTO_FIELD(Int32, type) = 1;
    DTO_FIELD_INFO(type)
    {
        info->description = ZH_WORDS_GETTER("home.field.carousel-type");
        info->required = false;
    }
};

#include OATPP_CODEGEN_END(DTO)

#endif // HOME_CAROUSEL_LIST_QUERY_H
