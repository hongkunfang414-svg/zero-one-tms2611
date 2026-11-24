/*
 Copyright Zero One Star. All rights reserved.

 @Author: w
 @Date: 2026/11/24 21:50:00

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
#include "LoadUnloadService.h"

#include "dao/waybill/WaybillVoucherDAO.h"
#include <stdexcept>
#include <string>

namespace
{
	// Convert the numeric string stored in the DO back to an unsigned integer
	uint64_t toUInt64(const std::string& value, const char* fieldName)
	{
		if (value.empty())
		{
			return 0;
		}
		try
		{
			std::size_t parsed = 0;
			const uint64_t result = std::stoull(value, &parsed);
			if (parsed != value.size())
			{
				throw std::invalid_argument(std::string("invalid ") + fieldName);
			}
			return result;
		}
		catch (const std::out_of_range&)
		{
			throw std::invalid_argument(std::string("invalid ") + fieldName);
		}
	}

	// The load / unload type is 1 load, 2 unload
	void validateType(int32_t type)
	{
		if (type != 1 && type != 2)
		{
			throw std::invalid_argument("type must be 1 (load) or 2 (unload)");
		}
	}
}

LoadUnloadRecordListDTO::Wrapper LoadUnloadService::queryRecordList(
	const LoadUnloadRecordListQuery::Wrapper& query)
{
	if (!query)
	{
		throw std::invalid_argument("query is required");
	}
	if (!query->waybillId || query->waybillId.getValue(0) <= 0)
	{
		throw std::invalid_argument("waybillId is required and must be a positive integer");
	}

	const uint64_t waybillId =
		static_cast<uint64_t>(query->waybillId.getValue(0));
	const bool filterType = query->type != nullptr;
	const int32_t type = filterType ? query->type.getValue(0) : 0;
	if (filterType)
	{
		validateType(type);
	}

	WaybillVoucherDAO dao;
	const std::list<PtrWaybillVoucherDO> records =
		dao.selectByWaybillId(waybillId, filterType, type);

	auto data = LoadUnloadRecordListDTO::createShared();
	for (const auto& record : records)
	{
		auto item = LoadUnloadRecordListItemDTO::createShared();
		item->voucherId = static_cast<v_int64>(
			toUInt64(record->getWaybillVoucherId(), "voucherId"));
		item->type = static_cast<v_int32>(record->getType());
		item->location = record->getLocation();
		item->operateTime = record->getCreateTime();
		data->rows->push_back(item);
	}
	return data;
}

LoadUnloadDetailDTO::Wrapper LoadUnloadService::queryDetail(
	const LoadUnloadDetailQuery::Wrapper& query)
{
	if (!query)
	{
		throw std::invalid_argument("query is required");
	}
	if (!query->voucherId || query->voucherId.getValue(0) <= 0)
	{
		throw std::invalid_argument("voucherId is required and must be a positive integer");
	}

	const uint64_t voucherId =
		static_cast<uint64_t>(query->voucherId.getValue(0));

	WaybillVoucherDAO dao;
	const PtrWaybillVoucherDO record = dao.selectById(voucherId);
	if (!record)
	{
		throw std::runtime_error("load/unload record not found");
	}

	auto data = LoadUnloadDetailDTO::createShared();
	data->voucherId = static_cast<v_int64>(
		toUInt64(record->getWaybillVoucherId(), "voucherId"));
	data->waybillId = static_cast<v_int64>(
		toUInt64(record->getWaybillId(), "waybillId"));
	data->type = static_cast<v_int32>(record->getType());
	data->location = record->getLocation();
	data->longitude = record->getLongitude();
	data->latitude = record->getLatitude();
	data->attachment = record->getAttachment();
	data->sceneAttachment = record->getSceneAttachment();
	data->poundListAttachment = record->getPoundListAttachment();
	data->operateTime = record->getCreateTime();
	// The pound weight is not stored in t_waybill_voucher, keep it null
	return data;
}
