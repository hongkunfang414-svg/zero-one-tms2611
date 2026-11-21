#pragma once
/*
 Copyright Zero One Star. All rights reserved.
 @Author: w
 @Date: 2026/11/21
 Licensed under the Apache License, Version 2.0 (the "License");
*/
#ifndef HOME_CAROUSEL_LIST_CONTROLLER_H
#define HOME_CAROUSEL_LIST_CONTROLLER_H

#include "domain/query/home/CarouselListQuery.h"
#include "domain/vo/home/CarouselListVO.h"
using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("home.tag")

class CarouselListController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(CarouselListController);
public:
    API_DEF_ENDPOINT_INFO_AUTH(
        ZH_WORDS_GETTER("home.carousel-list.summary"), queryCarouselList,
        CarouselListJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(CarouselListQuery);
        info->responses.at(Status::CODE_200).addExample(
            "success", execQueryCarouselList(CarouselListQuery::createShared())););

    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET, "/home/query-carousel-list", queryCarouselList,
        CarouselListQuery, execQueryCarouselList(query));

private:
    static CarouselListJsonVO::Wrapper execQueryCarouselList(
        const CarouselListQuery::Wrapper& query);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // HOME_CAROUSEL_LIST_CONTROLLER_H
