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
#ifndef _FILE_CONTROLLER_H_
#define _FILE_CONTROLLER_H_

#include "ApiHelper.h"
#include "ServerInfo.h"
#include "domain/vo/BaseJsonVO.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("file.tag")

/**
 * File query endpoints for the mobile side.
 */
class FileController : public oatpp::web::server::api::ApiController
{
	// Declare controller access entry
	API_ACCESS_DECLARE(FileController);
public:
	// Endpoint info: query file URL by file key
	API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("file.query-by-key.summary"),
		queryFileUrl, StringJsonVO::Wrapper, API_TAG,
		API_DEF_ADD_QUERY_PARAMS(String, "fileKey", ZH_WORDS_GETTER("file.field.file-key"), "group1/M00/00/00/test-dict.xlsx", true);
	);
	// Endpoint binding
	API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/file/query-by-key", queryFileUrl,
		QUERY(String, fileKey), execQueryFileUrl(fileKey));
private:
	// Execute file URL query, mock data for now
	StringJsonVO::Wrapper execQueryFileUrl(const String& fileKey)
	{
		// TODO: query t_file by fileKey and compose the nginx URL later
		auto vo = StringJsonVO::createShared();
		// Mock URL composed with the nginx prefix
		vo->data = "http://127.0.0.1:8088/" + fileKey;
		return vo;
	}
};

#undef API_TAG

#include OATPP_CODEGEN_END(ApiController)

#endif // !_FILE_CONTROLLER_H_
