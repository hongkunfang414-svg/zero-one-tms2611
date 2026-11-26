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
#include "dao/data_selection/DictDAO.h"
#include "dao/data_selection/FleetDAO.h"

#include <algorithm>
#include <cstdint>
#include <list>
#include <stdexcept>
#include <string>

namespace
{
    // Parse the numeric string stored in a DO, an empty value becomes 0
    uint64_t parseId(const std::string& value)
    {
        if (value.empty())
        {
            return 0;
        }
        try
        {
            return std::stoull(value);
        }
        catch (const std::exception&)
        {
            return 0;
        }
    }
}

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

oatpp::List<DictValueDTO::Wrapper> DataSelectionService::listDictNames(
    const DictNameQuery::Wrapper& query)
{
    if (!query)
    {
        throw std::invalid_argument("dict name query is required");
    }

    const std::string keyCode = query->dictKeyCode.getValue("");
    if (keyCode.empty())
    {
        throw std::invalid_argument("dictKeyCode is required");
    }
    if (keyCode.size() > 50)
    {
        throw std::invalid_argument("dictKeyCode must be at most 50 characters");
    }

    const std::string keyword = query->keyword.getValue("");
    // Count the UTF-8 characters, one Chinese character takes three bytes
    const auto charCount = [](const std::string& text)
    {
        return std::count_if(text.begin(), text.end(),
            [](unsigned char ch) { return (ch & 0xc0) != 0x80; });
    };
    if (charCount(keyword) > 50)
    {
        throw std::invalid_argument("keyword must be at most 50 characters");
    }

    DictDAO dao;
    const std::list<PtrDictValueDO> rows = dao.selectValues(keyCode, keyword);

    auto result = oatpp::List<DictValueDTO::Wrapper>::createShared();
    for (const auto& row : rows)
    {
        auto dto = DictValueDTO::createShared();
        dto->dictValueId = static_cast<v_int64>(parseId(row->getDictValueId()));
        dto->valueCode = row->getValueCode();
        dto->valueName = row->getValueName();
        dto->sort = static_cast<v_int32>(row->getSort());
        result->push_back(dto);
    }
    return result;
}
