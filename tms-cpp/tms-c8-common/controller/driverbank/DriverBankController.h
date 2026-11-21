#pragma once
/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/20 16:00:00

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
#ifndef _DRIVER_BANK_CONTROLLER_H_
#define _DRIVER_BANK_CONTROLLER_H_

#include "ApiHelper.h"
#include "ServerInfo.h"
#include "domain/vo/BaseJsonVO.h"
#include "domain/query/driverbank/DriverBankQuery.h"
#include "domain/vo/driverbank/DriverBankNameVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("data-selection.tag")

/**
 * Driver bank card query endpoints for the mobile side.
 */
class DriverBankController : public oatpp::web::server::api::ApiController
{
	// Declare controller access entry
	API_ACCESS_DECLARE(DriverBankController);
public:
	// Endpoint info: query driver bank card name list by condition
	API_DEF_ENDPOINT_INFO_QUERY_AUTH(ZH_WORDS_GETTER("data-selection.driver-bank.summary"),
		queryDriverBankNameList, DriverBankQuery, DriverBankNameVOListVO::Wrapper, API_TAG);
	// Endpoint binding
	API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/driver-bank/query-all", queryDriverBankNameList,
		DriverBankQuery, execQueryDriverBankNameList(query));
private:
	// Execute driver bank card name list query, mock data for now
	DriverBankNameVOListVO::Wrapper execQueryDriverBankNameList(const DriverBankQuery::Wrapper& query)
	{
		// TODO: call service layer to query real data later
		auto vo = DriverBankNameVOListVO::createShared();
		// Mock item 1
		auto item1 = DriverBankNameVO::createShared();
		item1->bankId = 2001;
		item1->bankName = ZH_WORDS_GETTER("data-selection.mockData.bankName1");
		vo->data->push_back(item1);
		// Mock item 2
		auto item2 = DriverBankNameVO::createShared();
		item2->bankId = 2002;
		item2->bankName = ZH_WORDS_GETTER("data-selection.mockData.bankName2");
		vo->data->push_back(item2);
		return vo;
	}
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_DRIVER_BANK_CONTROLLER_H_
