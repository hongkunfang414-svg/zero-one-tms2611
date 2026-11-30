/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/24 15:40:00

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
#include "OilCardService.h"
#include "dao/oilcard/OilCardDAO.h"
#include <stdexcept>

namespace
{
	// Validate that a required id parameter is a positive integer string
	void validateRequiredId(const std::string& value, const char* fieldName)
	{
		if (value.empty())
		{
			throw std::invalid_argument(std::string(fieldName) + " is required");
		}
		try
		{
			std::size_t parsed = 0;
			const unsigned long long id = std::stoull(value, &parsed);
			if (parsed != value.size() || id == 0)
			{
				throw std::invalid_argument(std::string(fieldName) + " must be a positive number");
			}
		}
		catch (const std::out_of_range&)
		{
			throw std::invalid_argument(std::string(fieldName) + " must be a positive number");
		}
		catch (const std::invalid_argument&)
		{
			throw std::invalid_argument(std::string(fieldName) + " must be a positive number");
		}
	}
}

OilCardNameListVO::Wrapper OilCardService::queryNameList(const OilCardQuery::Wrapper& query)
{
	if (!query)
	{
		throw std::invalid_argument("query parameters are required");
	}
	const std::string driverId = query->driverId.getValue("");
	validateRequiredId(driverId, "driverId");
	const std::string enterpriseId = query->enterpriseId.getValue("");
	if (!enterpriseId.empty())
	{
		validateRequiredId(enterpriseId, "enterpriseId");
	}
	OilCardDAO dao;
	const std::list<PtrOilCardDO> oilCards = dao.selectNameList(driverId, enterpriseId);
	// Convert the DO list into the response VO list
	auto vo = OilCardNameListVO::createShared();
	for (const auto& oilCard : oilCards)
	{
		auto item = OilCardNameVO::createShared();
		item->oilCardId = std::stoull(oilCard->getOilCardId());
		item->oilCardNo = oilCard->getOilCardNo();
		vo->data->push_back(item);
	}
	return vo;
}
