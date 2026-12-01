#pragma once

#ifndef _NOTICE_QUERY_
#define _NOTICE_QUERY_

#include "../../GlobalInclude.h"
#include "domain/query/PageQuery.h"

#include OATPP_CODEGEN_BEGIN(DTO)

class NoticeQuery : public PageQuery
{
    DTO_INIT(NoticeQuery, PageQuery);
	//公告推送类型
    API_DTO_FIELD_REQUIRE(Int32, noticePushType, ZH_WORDS_GETTER("notice.field.noticePushType"), true);
	//公告标题
    API_DTO_FIELD_DEFAULT(String, title, ZH_WORDS_GETTER("notice.query-all.title"));
	//公告类型ID
    API_DTO_FIELD_DEFAULT(String, noticeTypeId, ZH_WORDS_GETTER("notice.field.noticeTypeId"));
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_NOTICE_QUERY_
