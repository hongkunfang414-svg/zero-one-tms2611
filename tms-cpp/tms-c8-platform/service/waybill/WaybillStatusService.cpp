/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/29 15:42:28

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
#include "WaybillStatusService.h"
#include "dao/waybill/WaybillStatusDAO.h"
#include <stdexcept>

CompleteWaybillVO::Wrapper WaybillStatusService::completeWaybill(const std::string& waybillId,
	const std::string& completeTime)
{
	WaybillStatusDAO dao;

	// The waybill must exist
	PtrWaybillDO waybill = dao.selectById(waybillId);
	if (!waybill)
		throw std::runtime_error("waybill does not exist.");

	// Only the waybill in transport can be completed
	if (waybill->getWaybillStatus() != STATUS_TRANSPORTING)
		throw std::runtime_error("only the waybill in transport can be completed.");

	// Update only the columns of this operation, the other columns keep their values
	WaybillDO update;
	update.setWaybillId(waybillId);
	update.setWaybillStatus(STATUS_COMPLETED);
	update.setCompleteTime(completeTime);

	// The status is checked again in the where clause, so two requests can not both succeed
	std::string where = "waybill_id = " + waybillId +
		" AND waybill_status = " + std::to_string(STATUS_TRANSPORTING);
	if (dao.update(update, where) != 1)
		throw std::runtime_error("waybill status has been changed, please refresh.");

	// DO -> VO
	auto vo = CompleteWaybillVO::createShared();
	vo->waybillId = waybillId;
	vo->waybillNumber = waybill->getWaybillNumber();
	vo->waybillStatus = STATUS_COMPLETED;
	vo->completeTime = completeTime;
	return vo;
}

CancelWaybillVO::Wrapper WaybillStatusService::cancelWaybill(const std::string& waybillId)
{
	WaybillStatusDAO dao;

	// The waybill must exist
	PtrWaybillDO waybill = dao.selectById(waybillId);
	if (!waybill)
		throw std::runtime_error("waybill does not exist.");

	// An already cancelled waybill can not be cancelled again
	if (waybill->getWaybillStatus() == STATUS_CANCELLED)
		throw std::runtime_error("the waybill has already been cancelled.");

	// Only the status is changed, the other columns keep their values
	WaybillDO update;
	update.setWaybillId(waybillId);
	update.setWaybillStatus(STATUS_CANCELLED);

	// The status is checked again in the where clause, so two requests can not both succeed
	std::string where = "waybill_id = " + waybillId +
		" AND waybill_status <> " + std::to_string(STATUS_CANCELLED);
	if (dao.update(update, where) != 1)
		throw std::runtime_error("waybill status has been changed, please refresh.");

	// DO -> VO
	auto vo = CancelWaybillVO::createShared();
	vo->waybillId = waybillId;
	vo->waybillNumber = waybill->getWaybillNumber();
	vo->waybillStatus = STATUS_CANCELLED;
	return vo;
}
