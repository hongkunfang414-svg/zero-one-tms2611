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
#include "DriverBankService.h"
#include "dao/driverbank/DriverBankDAO.h"
#include <stdexcept>

DriverBankNameVOListVO::Wrapper DriverBankService::queryNameList(const DriverBankQuery::Wrapper& query)
{
	if (!query)
	{
		throw std::invalid_argument("query parameters are required");
	}
	const std::string driverId = query->driverId.getValue("");
	if (driverId.empty())
	{
		throw std::invalid_argument("driverId is required");
	}
	try
	{
		std::size_t parsed = 0;
		const unsigned long long id = std::stoull(driverId, &parsed);
		if (parsed != driverId.size() || id == 0)
		{
			throw std::invalid_argument("driverId must be a positive number");
		}
	}
	catch (const std::out_of_range&)
	{
		throw std::invalid_argument("driverId must be a positive number");
	}
	catch (const std::invalid_argument&)
	{
		throw std::invalid_argument("driverId must be a positive number");
	}
	DriverBankDAO dao;
	const std::list<PtrDriverBankDO> bankCards = dao.selectNameList(driverId);
	// Convert the DO list into the response VO list
	auto vo = DriverBankNameVOListVO::createShared();
	for (const auto& bankCard : bankCards)
	{
		auto item = DriverBankNameVO::createShared();
		item->bankId = std::stoull(bankCard->getBankId());
		item->bankName = bankCard->getBankName();
		vo->data->push_back(item);
	}
	return vo;
}
