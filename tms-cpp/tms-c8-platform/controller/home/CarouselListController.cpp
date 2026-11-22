/*
 Copyright Zero One Star. All rights reserved.
 @Author: w
 @Date: 2026/11/21
 Licensed under the Apache License, Version 2.0 (the "License");
*/
#include "stdafx.h"
#include "CarouselListController.h"

CarouselListJsonVO::Wrapper CarouselListController::execQueryCarouselList(
    const CarouselListQuery::Wrapper& query)
{
    (void)query;
    auto item = CarouselListItemDTO::createShared();
    item->picId = 30001;
    item->title = "Sample Carousel";
    item->imageUrl = "https://example.com/carousel/30001.png";
    item->sequence = 1;

    auto data = CarouselListDTO::createShared();
    data->rows->push_back(item);
    auto result = CarouselListJsonVO::createShared();
    result->success(data);
    return result;
}
