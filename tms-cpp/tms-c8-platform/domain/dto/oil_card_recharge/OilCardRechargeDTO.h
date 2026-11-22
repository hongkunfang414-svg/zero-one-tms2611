#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: qibai
 @Date: 2026/11/22 14:13:24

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
#ifndef _OIL_CARD_RECHARGE_DTO_
#define _OIL_CARD_RECHARGE_DTO_

#include "../../GlobalInclude.h"
#include <string>

#include OATPP_CODEGEN_BEGIN(DTO)

/**
 * Request body of the endpoint "oil card recharge".
 * The fields are exactly the fields of the recharge form: the oil card that
 * receives the money and the remark.
 */
class OilCardRechargeDTO : public oatpp::DTO
{
	DTO_INIT(OilCardRechargeDTO, DTO);

	// Waybill id, primary key of table t_waybill
	DTO_FIELD(String, waybillId) = "1900000000000000001";
	DTO_FIELD_INFO(waybillId) {
		info->description = ZH_WORDS_GETTER("waybill.field.waybill-id");
		info->required = true;
	}

	// Oil card id, primary key of table t_oil_card
	DTO_FIELD(String, oilCardId) = "1900000000000000201";
	DTO_FIELD_INFO(oilCardId) {
		info->description = ZH_WORDS_GETTER("waybill.field.oil-card-id");
		info->required = true;
	}

	// Remark, at most 140 characters
	DTO_FIELD(String, remark) = "";
	DTO_FIELD_INFO(remark) {
		info->description = ZH_WORDS_GETTER("waybill.field.remark-limit");
	}
public:
	/**
	 * Validate the request parameters before the business logic runs.
	 * @return an empty string when the parameters are valid, otherwise the error message
	 */
	std::string validate()
	{
		if (!waybillId || waybillId->empty())
			return "waybillId invalidate.";
		if (waybillId->find_first_not_of("0123456789") != std::string::npos)
			return "waybillId invalidate.";
		if (!oilCardId || oilCardId->empty())
			return "oilCardId invalidate.";
		if (oilCardId->find_first_not_of("0123456789") != std::string::npos)
			return "oilCardId invalidate.";
		if (remark && remark->size() > 140)
			return "remark invalidate.";
		return "";
	}
};

#include OATPP_CODEGEN_END(DTO)
#endif // !_OIL_CARD_RECHARGE_DTO_
