/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/21 21:29:29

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
#include "CancelWaybillController.h"

CancelWaybillJsonVO::Wrapper CancelWaybillController::execCancelWaybill(
	const String& waybillId, const PayloadDTO& payload)
{
	auto jvo = CancelWaybillJsonVO::createShared();
	// The token payload is not used yet, it will be used by the service layer
	// to write the operator name into the waybill record.
	(void)payload;

	// Parameter validation
	std::string id = waybillId ? std::string(waybillId->c_str()) : std::string();
	if (id.empty() || id.find_first_not_of("0123456789") != std::string::npos)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = "waybillId invalidate.";
		return jvo;
	}

	// #TIP: This work order only produces the interface and the domain models.
	// The service layer, which checks that the waybill status is not 50 (already cancelled)
	// and updates the status to 50 (cancelled), will be implemented in a later work order.
	// For now the sample data defined in CancelWaybillVO is returned, so that the
	// Swagger document is able to show a complete response example.
	auto vo = CancelWaybillVO::createShared();
	jvo->success(vo);
	return jvo;
}
