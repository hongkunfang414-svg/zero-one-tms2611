/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 22:20:00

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
#include "AddLoadUnloadController.h"

LoadUnloadEditJsonVO::Wrapper AddLoadUnloadController::execAddLoadUnload(
	const AddLoadUnloadDTO::Wrapper& dto, const PayloadDTO& payload)
{
	auto jvo = LoadUnloadEditJsonVO::createShared();
	// The token payload is not used yet, it will be used by the service layer
	// to write the uploader into the voucher record.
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
	// The service layer, which checks that the waybill is not cut off and inserts
	// into t_waybill_voucher, will be implemented in a later work order.
	// For now the request body is echoed back so that the Swagger document shows
	// a complete response example.
	auto vo = LoadUnloadDetailDTO::createShared();
	vo->voucherId = 20001;
	vo->waybillId = dto->waybillId;
	vo->type = dto->type;
	vo->location = dto->location;
	vo->longitude = dto->longitude;
	vo->latitude = dto->latitude;
	vo->attachment = dto->attachment;
	vo->sceneAttachment = dto->sceneAttachment;
	vo->poundListAttachment = dto->poundListAttachment;
	vo->poundWeight = dto->poundWeight;
	vo->operateTime = dto->operateTime;
	jvo->success(vo);
	return jvo;
}
