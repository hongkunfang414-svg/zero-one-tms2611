#pragma once

#ifndef _NOTICE_CONTROLLER_
#define _NOTICE_CONTROLLER_

#include "domain/query/notice/NoticeQuery.h"
#include "domain/vo/notice/NoticeVO.h"
#include "ApiHelper.h"
#include "ServerInfo.h"

#include OATPP_CODEGEN_BEGIN(ApiController)

#define API_TAG ZH_WORDS_GETTER("notice.tags.t1")

class NoticeController : public oatpp::web::server::api::ApiController
{
    API_ACCESS_DECLARE(NoticeController);
public:
	//定义查询所有公告接口
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("notice.queryAll.summary"), queryAllNotices,
        NoticePageJsonVO::Wrapper, API_TAG,
        namespace web = oatpp::web;
        API_DEF_QUERY_PARAM_BUILD(NoticeQuery);
    );
    API_HANDLER_ENDPOINT_QUERY_AUTH(API_M_GET, "/notice/query-all", queryAllNotices,
        NoticeQuery, execQueryAllNotices(query, authObject));

	//定义查询单个公告接口
    API_DEF_ENDPOINT_INFO_AUTH(ZH_WORDS_GETTER("notice.queryOne.summary"), queryOneNotice,
        NoticeDetailJsonVO::Wrapper, API_TAG,
        API_DEF_ADD_QUERY_PARAMS(String, "noticeId", ZH_WORDS_GETTER("notice.field.noticeId"), "10086", true);
    );
    API_HANDLER_ENDPOINT_AUTH(API_M_GET, "/notice/query-one", queryOneNotice,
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
