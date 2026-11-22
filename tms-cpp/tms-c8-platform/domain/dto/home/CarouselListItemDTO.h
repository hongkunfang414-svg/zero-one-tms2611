#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/21

 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef HOME_CAROUSEL_LIST_ITEM_DTO_H
#define HOME_CAROUSEL_LIST_ITEM_DTO_H

#include "../../GlobalInclude.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class CarouselListItemDTO : public oatpp::DTO
{
    DTO_INIT(CarouselListItemDTO, DTO);

    DTO_FIELD(Int64, picId);
    DTO_FIELD_INFO(picId) { info->description = ZH_WORDS_GETTER("home.field.pic-id"); }

    DTO_FIELD(String, title);
    DTO_FIELD_INFO(title) { info->description = ZH_WORDS_GETTER("home.field.title"); }

    DTO_FIELD(String, imageUrl);
    DTO_FIELD_INFO(imageUrl) { info->description = ZH_WORDS_GETTER("home.field.image-url"); }

    DTO_FIELD(Int32, sequence);
    DTO_FIELD_INFO(sequence) { info->description = ZH_WORDS_GETTER("home.field.sequence"); }
};

class CarouselListDTO : public oatpp::DTO
{
    DTO_INIT(CarouselListDTO, DTO);

    DTO_FIELD(List<CarouselListItemDTO::Wrapper>, rows) =
        List<CarouselListItemDTO::Wrapper>::createShared();
    DTO_FIELD_INFO(rows) { info->description = ZH_WORDS_GETTER("home.field.carousel-list"); }
};

#include OATPP_CODEGEN_END(DTO)

#endif // HOME_CAROUSEL_LIST_ITEM_DTO_H
