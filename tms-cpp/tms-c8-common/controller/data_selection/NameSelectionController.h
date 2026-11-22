#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: C8 interface contract draft
 @Date: 2026/11/20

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
#ifndef C8_NAME_SELECTION_CONTROLLER_H
#define C8_NAME_SELECTION_CONTROLLER_H

#include "domain/vo/BaseJsonVO.h"
using namespace oatpp;
#include "domain/query/data_selection/TrailerNameQuery.h"
#include "domain/query/data_selection/FleetNameQuery.h"
#include "domain/vo/data_selection/TrailerNameVO.h"
#include "domain/vo/data_selection/FleetNameVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("data-selection.tag")

class NameSelectionController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(NameSelectionController);
public:
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.trailer.summary"),
        queryTrailerNames, TrailerNamePageJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(TrailerNameQuery);
        info->description = ZH_WORDS_GETTER("data-selection.description");
        info->queryParams["pageIndex"].required = false;
        info->queryParams["pageSize"].required = false;
        info->responses[Status::CODE_200].addExample("mock", TrailerNamePageJsonVO::createShared());
        auto invalidParameters = NoDataJsonVO::createShared();
        invalidParameters->code = 9994;
        invalidParameters->message = ZH_WORDS_GETTER("data-selection.error.invalid");
        info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_400, "application/json")
            .addExample("invalid", invalidParameters);
        auto unauthorized = NoDataJsonVO::createShared();
        unauthorized->code = 401;
        unauthorized->message = ZH_WORDS_GETTER("data-selection.error.unauthorized");
        info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_401, "application/json")
            .addExample("unauthorized", unauthorized);
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/data-selection/trailer/query-names",
        queryTrailerNames,
        TrailerNameQuery,
        execTrailerNames(query)
    );

    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("data-selection.fleet.summary"),
        queryFleetNames, FleetNamePageJsonVO::Wrapper, API_TAG,
        API_DEF_QUERY_PARAM_BUILD(FleetNameQuery);
        info->queryParams["pageIndex"].required = false;
        info->queryParams["pageSize"].required = false;
        info->description = ZH_WORDS_GETTER("data-selection.description");
        info->responses[Status::CODE_200].addExample("mock", FleetNamePageJsonVO::createShared());
        auto invalidParameters = NoDataJsonVO::createShared();
        invalidParameters->code = 9994;
        invalidParameters->message = ZH_WORDS_GETTER("data-selection.error.invalid");
        info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_400, "application/json")
            .addExample("invalid", invalidParameters);
        auto unauthorized = NoDataJsonVO::createShared();
        unauthorized->code = 401;
        unauthorized->message = ZH_WORDS_GETTER("data-selection.error.unauthorized");
        info->addResponse<NoDataJsonVO::Wrapper>(Status::CODE_401, "application/json")
            .addExample("unauthorized", unauthorized);
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(
        API_M_GET,
        "/data-selection/fleet/query-names",
        queryFleetNames,
        FleetNameQuery,
        execFleetNames(query)
    );

private:
    TrailerNamePageJsonVO::Wrapper execTrailerNames(const TrailerNameQuery::Wrapper& query);
    FleetNamePageJsonVO::Wrapper execFleetNames(const FleetNameQuery::Wrapper& query);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // C8_NAME_SELECTION_CONTROLLER_H
