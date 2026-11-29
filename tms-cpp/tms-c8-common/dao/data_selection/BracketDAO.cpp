/*
 Copyright Zero One Star. All rights reserved.

 @Author: lsh
 @Date: 2026/11/23 22:15:04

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
#include "BracketDAO.h"
#include "BracketMapper.h"
#include "DataSelectionSql.h"

std::string BracketDAO::queryConditionBuilder(
    const TrailerNameQuery::Wrapper& query,
    int64_t enterpriseId,
    SqlParams& params)
{
    std::string condition = " WHERE enterprise_id = ? AND deleted_flag = 0";
    SQLPARAMS_PUSH(params, "ll", int64_t, enterpriseId);

    const std::string keyword = query->bracketNo.getValue("");
    if (!keyword.empty())
    {
        condition += " AND LOCATE(?, bracket_no) > 0";
        SQLPARAMS_PUSH(params, "s", std::string, keyword);
    }

    return condition;
}

uint64_t BracketDAO::count(
    const TrailerNameQuery::Wrapper& query,
    int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT COUNT(*) FROM t_bracket";
    sql += queryConditionBuilder(query, enterpriseId, params);
    return dataSelection::count(*sqlSession, sql, params);
}

std::list<PtrBracketDO> BracketDAO::selectWithPage(
    const TrailerNameQuery::Wrapper& query,
    int64_t enterpriseId)
{
    SqlParams params;
    std::string sql = "SELECT bracket_id, bracket_no FROM t_bracket";
    sql += queryConditionBuilder(query, enterpriseId, params);

    const uint64_t pageIndex = query->pageIndex.getValue(1);
    const uint64_t pageSize = query->pageSize.getValue(10);
    const uint64_t offset = (pageIndex - 1) * pageSize;
    sql += " ORDER BY bracket_id ASC LIMIT ? OFFSET ?";
    SQLPARAMS_PUSH(params, "ull", uint64_t, pageSize);
    SQLPARAMS_PUSH(params, "ull", uint64_t, offset);

    return dataSelection::query<PtrBracketDO>(*sqlSession, sql, params, BracketMapper());
}