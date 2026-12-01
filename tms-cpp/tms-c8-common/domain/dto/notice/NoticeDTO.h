#pragma once

#ifndef _NOTICE_DTO_
#define _NOTICE_DTO_

#include "../../GlobalInclude.h"
#include "domain/dto/PageDTO.h"

#include OATPP_CODEGEN_BEGIN(DTO)
/**
 * 定义一个公告摘要DTO，包含公告的基本信息。
 */ 
class NoticeSummaryDTO : public oatpp::DTO
{
    DTO_INIT(NoticeSummaryDTO, DTO);
    //ID
    API_DTO_FIELD_REQUIRE(String, noticeId, ZH_WORDS_GETTER("notice.field.noticeId"), true);
	//标题
    API_DTO_FIELD_REQUIRE(String, title, ZH_WORDS_GETTER("notice.field.title"), true);
	//公告类型ID
    API_DTO_FIELD_REQUIRE(String, noticeTypeId, ZH_WORDS_GETTER("notice.field.noticeTypeId"), true);
	//发布时间
    API_DTO_FIELD_REQUIRE(String, publishTime, ZH_WORDS_GETTER("notice.field.publishTime"), true);
	//作者
    API_DTO_FIELD_DEFAULT(String, author, ZH_WORDS_GETTER("notice.field.author"));
};

class NoticeDetailDTO : public NoticeSummaryDTO
{
    DTO_INIT(NoticeDetailDTO, NoticeSummaryDTO);
	//公告内容
    API_DTO_FIELD_REQUIRE(String, contentText, ZH_WORDS_GETTER("notice.field.contentText"), true);
	//附件
    API_DTO_FIELD_DEFAULT(String, attachment, ZH_WORDS_GETTER("notice.field.attachment"));
};

class NoticePageDTO : public PageDTO<NoticeSummaryDTO::Wrapper>
{
    DTO_INIT(NoticePageDTO, PageDTO<NoticeSummaryDTO::Wrapper>);
};

#include OATPP_CODEGEN_END(DTO)

#endif // !_NOTICE_DTO_
