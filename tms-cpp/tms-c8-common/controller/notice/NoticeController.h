#pragma once
/*
 Copyright Zero One Star. All rights reserved.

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

#ifndef _NOTICE_CONTROLLER_
#define _NOTICE_CONTROLLER_

#include "domain/query/notice/NoticeQuery.h"
#include "domain/vo/notice/NoticeVO.h"
#include "ApiHelper.h"
#include "ServerInfo.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("notice.tag")

class NoticeController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(NoticeController);
public:
	// Define the query-all notice interface
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("notice.query-all.summary"), queryAllNotices,
        NoticePageJsonVO::Wrapper, API_TAG,
        namespace web = oatpp::web;
        API_DEF_QUERY_PARAM_BUILD(NoticeQuery);
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/app/common/notice/query-all", queryAllNotices,
        NoticeQuery, execQueryAllNotices(query, authObject));

	// Define the query-one notice interface
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("notice.query-one.summary"), queryOneNotice,
        NoticeDetailJsonVO::Wrapper, API_TAG,
        API_DEF_ADD_QUERY_PARAMS(String, "noticeId", ZH_WORDS_GETTER("notice.field.noticeId"), "10086", true);
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/app/common/notice/query-one", queryOneNotice,
        QUERY(String, noticeId), execQueryOneNotice(noticeId, authObject));

private:
    NoticePageJsonVO::Wrapper execQueryAllNotices(const NoticeQuery::Wrapper& query,
        const std::shared_ptr<CustomerAuthorizeObject>& authObject);
    NoticeDetailJsonVO::Wrapper execQueryOneNotice(const String& noticeId,
        const std::shared_ptr<CustomerAuthorizeObject>& authObject);
};

#undef API_TAG
#include OATPP_CODEGEN_END(ApiController)

#endif // !_NOTICE_CONTROLLER_
