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
#include "EmployeeService.h"
#include "dao/employee/EmployeeDAO.h"
#include <stdexcept>

EmployeeNameVOListVO::Wrapper EmployeeService::queryNameList(const EmployeeQuery::Wrapper& query)
{
	if (!query)
	{
		throw std::invalid_argument("query parameters are required");
	}
	const std::string actualName = query->actualName.getValue("");
	const std::string departmentId = query->departmentId.getValue("");
	if (!departmentId.empty())
	{
		try
		{
			std::size_t parsed = 0;
			const unsigned long long id = std::stoull(departmentId, &parsed);
			if (parsed != departmentId.size() || id == 0)
			{
				throw std::invalid_argument("departmentId must be a positive number");
			}
		}
		catch (const std::out_of_range&)
		{
			throw std::invalid_argument("departmentId must be a positive number");
		}
		catch (const std::invalid_argument&)
		{
			throw std::invalid_argument("departmentId must be a positive number");
		}
	}
	EmployeeDAO dao;
	const std::list<PtrEmployeeDO> employees = dao.selectNameList(actualName, departmentId);
	// Convert the DO list into the response VO list
	auto vo = EmployeeNameVOListVO::createShared();
	for (const auto& employee : employees)
	{
		auto item = EmployeeNameVO::createShared();
		item->employeeId = std::stoull(employee->getEmployeeId());
		item->actualName = employee->getActualName();
		vo->data->push_back(item);
	}
	return vo;
}
