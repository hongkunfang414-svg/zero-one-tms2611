/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/24 16:40:11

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
#include "WaybillDAO.h"
#include "WaybillMapper.h"

PtrWaybillDO WaybillDAO::selectById(const std::string& waybillId)
{
	// Only the columns used by the waybill operations are selected
	string sql = "SELECT waybill_id, waybill_number, enterprise_id, shipper_id, driver_id, vehicle_id, "
		"waybill_status, complete_time "
		"FROM t_waybill WHERE waybill_id = ?";
	return sqlSession->executeQueryOne<PtrWaybillDO>(sql, WaybillMapper(), "%s", waybillId);
}
