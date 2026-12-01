
#include "stdafx.h"
#include "NoticeController.h"
#include "service/notice/NoticeService.h"

#include <charconv>
#include <cstdint>
#include <stdexcept>
#include <string>

namespace
{
    // Return the first non-empty entry of a comma separated header value
    std::string firstToken(const oatpp::String& value)
    {
        if (!value || value->empty()) {
            return {};
        }
        std::string text = value.getValue("");
        const auto comma = text.find(',');
        if (comma != std::string::npos) {
            text.erase(comma);
        }
        const auto first = text.find_first_not_of(" \t");
        const auto last = text.find_last_not_of(" \t");
        return first == std::string::npos ? std::string() : text.substr(first, last - first + 1);
    }

    // Resolve the client IP from the gateway forwarded headers
    std::string resolveClientIp(
        const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request)
    {
        if (!request) {
            return "unknown";
        }
        if (auto ip = firstToken(request->getHeader("X-Forwarded-For")); !ip.empty()) {
            return ip;
        }
        if (auto ip = firstToken(request->getHeader("X-Real-IP")); !ip.empty()) {
            return ip;
        }
        if (auto ip = firstToken(request->getHeader("Proxy-Client-IP")); !ip.empty()) {
            return ip;
        }
        return "unknown";
    }

    // Resolve the raw User-Agent header
    std::string resolveUserAgent(
        const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request)
    {
        if (!request) {
            return {};
        }
        const auto value = request->getHeader("User-Agent");
        return value ? value.getValue("") : std::string();
    }
}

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
    const std::shared_ptr<oatpp::web::protocol::http::incoming::Request>& request,
    const std::shared_ptr<CustomerAuthorizeObject>& authObject)
{
    auto result = NoticeDetailJsonVO::createShared();

    if (!authObject) {
        result->init(nullptr, RS_UNAUTHORIZED);
        return result;
    }

    const auto id = noticeId.getValue("");
    std::uint64_t numericId = 0;
    const auto* end = id.data() + id.size();
    const auto parsed = std::from_chars(id.data(), end, numericId);
    if (parsed.ec != std::errc{} || parsed.ptr != end || numericId == 0) {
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
        auto detail = NoticeService().getNoticeDetail(noticeId, payload,
            resolveClientIp(request), resolveUserAgent(request));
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

