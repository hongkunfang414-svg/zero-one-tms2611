/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/23 23:40:29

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
#include "stdafx.h"
#include "DataSelectionService.h"
#include "dao/data_selection/BracketDAO.h"
#include "dao/data_selection/FleetDAO.h"

TrailerNamePageDTO::Wrapper DataSelectionService::listTrailerNames(
    const TrailerNameQuery::Wrapper& query,
    int64_t enterpriseId)
{
    auto page = TrailerNamePageDTO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->rows = oatpp::List<TrailerNameDTO::Wrapper>::createShared();

    BracketDAO dao;
    const uint64_t total = dao.count(query, enterpriseId);
    page->total = static_cast<int64_t>(total);
    page->calcPages();

    if (total == 0)
    {
        return page;
    }

    const auto rows = dao.selectWithPage(query, enterpriseId);
    for (const auto& row : rows)
    {
        auto dto = TrailerNameDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, row, bracketId, BracketId, bracketNo, BracketNo);
        page->addData(dto);
    }

    return page;
}

FleetNamePageDTO::Wrapper DataSelectionService::listFleetNames(
    const FleetNameQuery::Wrapper& query,
    int64_t enterpriseId)
{
    auto page = FleetNamePageDTO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->rows = oatpp::List<FleetNameDTO::Wrapper>::createShared();

    FleetDAO dao;
    const uint64_t total = dao.count(query, enterpriseId);
    page->total = static_cast<int64_t>(total);
    page->calcPages();

    if (total == 0)
    {
        return page;
    }

    const auto rows = dao.selectWithPage(query, enterpriseId);
    for (const auto& row : rows)
    {
        auto dto = FleetNameDTO::createShared();
        ZO_STAR_DOMAIN_DO_TO_DTO_1(dto, row, fleetId, FleetId, fleetName, FleetName);
        page->addData(dto);
    }

    return page;
}