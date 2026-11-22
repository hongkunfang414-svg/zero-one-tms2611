#include "stdafx.h"

#include <cassert>
#include <cstdlib>
#include <ctime>
#include <string>

#include "DbInit.h"
#include "dao/feedback/FeedbackDAO.h"
#include "domain/dto/feedback_dto.hpp"
#include "dao/feedback/FeedbackMapper.h"
#include "dao/systemconfig/SystemConfigMapper.h"
#include "domain/query/agreement_query.hpp"
#include "domain/query/feedback_query.hpp"
#include "domain/vo/agreement/AgreementJsonVO.h"
#include "domain/vo/feedback/FeedbackJsonVO.h"
#include "domain/vo/feedback/FeedbackPageJsonVO.h"
#include "service/feedback/FeedbackService.h"
#include "service/systemconfig/AgreementService.h"

int main()
{
    {
        auto dto = FeedbackSubmitDTO::createShared();
        dto->content = "valid feedback";
        dto->attachment = "https://example.com/feedback.png";
        assert(dto->validate().empty());
    }

    {
        auto dto = FeedbackSubmitDTO::createShared();
        dto->content = "";
        assert(!dto->validate().empty());
    }

    {
        auto dto = FeedbackSubmitDTO::createShared();
        dto->content = "   ";
        assert(!dto->validate().empty());
    }

    {
        auto dto = FeedbackSubmitDTO::createShared();
        dto->content = std::string(501, 'a');
        assert(!dto->validate().empty());
    }

    {
        auto dto = FeedbackSubmitDTO::createShared();
        dto->content = "valid feedback";
        dto->attachment = std::string(501, 'a');
        assert(!dto->validate().empty());
    }

    {
        auto query = FeedbackQuery::createShared();
        assert(query->validate().empty());
    }

    {
        auto query = FeedbackQuery::createShared();
        query->pageIndex = oatpp::UInt64(static_cast<v_uint64>(0));
        assert(!query->validate().empty());
    }

    {
        auto query = FeedbackQuery::createShared();
        query->pageSize = oatpp::UInt64(static_cast<v_uint64>(0));
        assert(!query->validate().empty());
    }

    {
        auto query = FeedbackQuery::createShared();
        query->pageSize = oatpp::UInt64(static_cast<v_uint64>(101));
        assert(!query->validate().empty());
    }

    {
        auto query = FeedbackQuery::createShared();
        query->startDate = "2026/11/01";
        assert(!query->validate().empty());
    }

    {
        auto query = FeedbackQuery::createShared();
        query->startDate = "2026-11-20";
        query->endDate = "2026-11-01";
        assert(!query->validate().empty());
    }

    {
        auto query = FeedbackQuery::createShared();
        query->startDate = "2026-11-01";
        query->endDate = "2026-11-20";
        assert(query->validate().empty());
    }

    {
        auto query = FeedbackDetailQuery::createShared();
        query->feedbackId = oatpp::Int64(static_cast<v_int64>(10001));
        assert(query->validate().empty());
        query->feedbackId = oatpp::Int64(static_cast<v_int64>(0));
        assert(!query->validate().empty());
    }

    {
        auto query = AgreementQuery::createShared();
        query->type = "user_agreement";
        assert(query->validate().empty());
        query->type = "privacy_agreement";
        assert(query->validate().empty());
        query->type = "invalid";
        assert(!query->validate().empty());
    }

    {
        FeedbackDO feedback;
        SystemConfigDO config;
        FeedbackMapper feedbackMapper;
        SystemConfigMapper configMapper;
        (void)feedback;
        (void)config;
        (void)feedbackMapper;
        (void)configMapper;
        (void)FeedbackJsonVO::createShared();
        (void)FeedbackPageJsonVO::createShared();
        (void)AgreementJsonVO::createShared();
        FeedbackService feedbackService;
        AgreementService agreementService;
        (void)feedbackService;
        (void)agreementService;
    }

    const char* password = std::getenv("TMS_TEST_DB_PASSWORD");
    if (password && std::string(password).size() > 0)
    {
        const char* database = std::getenv("TMS_TEST_DB_NAME");
        const std::string databaseName =
            database && std::string(database).size() > 0 ? database : "zo_tms";
        assert(DbInit::initDbPool(DBConfig(
            "root",
            password,
            databaseName,
            "127.0.0.1",
            3306,
            2)));

        bool databaseSmokePassed = true;
        std::string insertedId;
        const std::string marker =
            "feedback-smoke-" + std::to_string(static_cast<long long>(std::time(nullptr)));

        try
        {
            PayloadDTO payload;
            payload.setId("1");
            payload.setUsername("feedback-smoke");
            payload.setUserType(2);
            payload.setUserTypeDesc("driver");

            auto submitDto = FeedbackSubmitDTO::createShared();
            submitDto->content = marker;
            submitDto->attachment = "https://example.com/feedback-smoke.png";
            insertedId = FeedbackService().submit(submitDto, payload);
            if (insertedId.empty())
            {
                databaseSmokePassed = false;
            }
            else
            {
                const auto detail = FeedbackService().detail(std::stoull(insertedId));
                if (!detail || detail->content.getValue("") != marker)
                {
                    databaseSmokePassed = false;
                }
            }

            auto query = FeedbackQuery::createShared();
            query->pageIndex = oatpp::UInt64(static_cast<v_uint64>(1));
            query->pageSize = oatpp::UInt64(static_cast<v_uint64>(10));
            query->searchWord = marker;
            const auto page = FeedbackService().query(query);
            if (!page || !page->rows || page->rows->size() != 1)
            {
                databaseSmokePassed = false;
            }

            auto agreementQuery = AgreementQuery::createShared();
            agreementQuery->type = "user_agreement";
            const auto agreement = AgreementService().getContent(agreementQuery);
            if (!agreement || !agreement->content)
            {
                databaseSmokePassed = false;
            }
        }
        catch (const std::exception&)
        {
            databaseSmokePassed = false;
        }

        if (!insertedId.empty())
        {
            FeedbackDAO cleanup;
            cleanup.deleteById<FeedbackDO>(insertedId);
        }
        DbInit::releasePool();
        assert(databaseSmokePassed);
    }

    return 0;
}
