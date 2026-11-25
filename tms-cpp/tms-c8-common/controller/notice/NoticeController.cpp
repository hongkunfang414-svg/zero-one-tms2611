
#include "stdafx.h"
#include "NoticeController.h"
#include "service/notice/NoticeService.h"

#include <charconv>
#include <cstdint>
#include <stdexcept>

NoticePageJsonVO::Wrapper NoticeController::execQueryAllNotices(const NoticeQuery::Wrapper& query,
    const std::shared_ptr<CustomerAuthorizeObject>& authObject)
{
    auto result = NoticePageJsonVO::createShared();

    if (!authObject) {
        result->init(nullptr, RS_UNAUTHORIZED);
        return result;
    }

    const auto pushType = query ? query->noticePushType.getValue(0) : 0;
    if (!query || (pushType != 1 && pushType != 2) ||
        query->pageIndex.getValue(0) == 0 ||
        query->pageSize.getValue(0) == 0) {
        result->init(nullptr, RS_PARAMS_INVALID);
        return result;
    }

    const auto& payload = authObject->getPayload();
    if (payload.getEnterpriseId() <= 0 || payload.getUserType() != pushType) {
        result->init(nullptr, RS_FORBIDDEN);
        return result;
    }

    try {
        auto page = NoticeService().listNotices(query, payload);
        result->success(page);
    }
    catch (const std::invalid_argument&) {
        result->init(nullptr, RS_PARAMS_INVALID);
    }
    catch (const std::exception&) {
        result->init(nullptr, RS_SERVER_ERROR);
    }

    return result;
}

NoticeDetailJsonVO::Wrapper NoticeController::execQueryOneNotice(const String& noticeId,
    const std::shared_ptr<CustomerAuthorizeObject>& authObject)
{
    auto result = NoticeDetailJsonVO::createShared();

    if (!authObject) {
        result->init(nullptr, RS_UNAUTHORIZED);
        return result;
    }

    const auto id = noticeId.getValue("");
    std::int64_t numericId = 0;
    const auto* end = id.data() + id.size();
    const auto parsed = std::from_chars(id.data(), end, numericId);
    if (parsed.ec != std::errc{} || parsed.ptr != end || numericId <= 0) {
        result->init(nullptr, RS_PARAMS_INVALID);
        return result;
    }

    const auto& payload = authObject->getPayload();
    const auto userType = payload.getUserType();
    if (payload.getEnterpriseId() <= 0 || (userType != 1 && userType != 2)) {
        result->init(nullptr, RS_FORBIDDEN);
        return result;
    }

    try {
        auto detail = NoticeService().getNoticeDetail(noticeId, payload);
        if (!detail) {
            result->init(nullptr, RS_FAIL);
            result->message = "Notice is unavailable";
            return result;
        }

        result->success(detail);
    }
    catch (const std::invalid_argument&) {
        result->init(nullptr, RS_PARAMS_INVALID);
    }
    catch (const std::exception&) {
        result->init(nullptr, RS_SERVER_ERROR);
    }

    return result;
}
