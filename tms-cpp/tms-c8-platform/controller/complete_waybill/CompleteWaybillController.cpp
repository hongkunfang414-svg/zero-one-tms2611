/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/24 09:03:18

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
#include "CompleteWaybillController.h"

CompleteWaybillJsonVO::Wrapper CompleteWaybillController::execCompleteWaybill(
	const CompleteWaybillDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = CompleteWaybillJsonVO::createShared();
	// The token payload is not used yet, it will be used by the service layer
	// to write the operator name into the waybill record.
	(void)payload;

	// Parameter validation
	if (!dto)
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		jvo->message = "request body invalidate.";
		return jvo;
	}
	std::string errmsg = dto->validate();
	if (errmsg != "")
	{
		jvo->init(nullptr, RS_PARAMS_INVALID);
		// Return the detailed reason so the client knows which field is wrong
		jvo->message = errmsg;
		return jvo;
	}

	// #TIP: This work order only produces the interface and the domain models.
	// The service layer, which checks whether the waybill status is 20 (in transport)
	// and updates the status to 30 (transport completed) together with complete_time,
	// will be implemented in a later work order.
	// For now the sample data defined in CompleteWaybillVO is returned, so that the
	// Swagger document is able to show a complete response example.
	auto vo = CompleteWaybillVO::createShared();
	jvo->success(vo);
	return jvo;
}
