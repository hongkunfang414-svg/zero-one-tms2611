/*
 Copyright Zero One Star. All rights reserved.

 @Author: awei
 @Date: 2022/11/29 16:43:14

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
#include "stdafx.h"
#include <sstream>
#include <algorithm>
#include <string>
#include <iostream>
#include "oatpp/web/protocol/http/outgoing/ResponseFactory.hpp"
#include "SystemInterceptor.h"
#include "Message.h"
#include "domain/vo/NoDataJsonVO.h"
#include "ApiHelper.h"

using namespace oatpp::web::protocol::http;
using namespace oatpp::web::protocol::http::outgoing;

// CORS Attribute Settings
#define CROS_FIELD_SETTING(__RES__) \
__RES__->putHeaderIfNotExists("Access-Control-Allow-Origin", "*"); \
__RES__->putHeaderIfNotExists("Access-Control-Allow-Methods", "*"); \
__RES__->putHeaderIfNotExists("Access-Control-Expose-Headers", "*"); \
__RES__->putHeaderIfNotExists("Access-Control-Allow-Credentials", "true"); \
__RES__->putHeaderIfNotExists("Access-Control-Allow-Headers", "Content-Type,Access-Token,Authorization");

std::shared_ptr<oatpp::web::server::interceptor::RequestInterceptor::OutgoingResponse> CrosRequestInterceptor::intercept(const std::shared_ptr<IncomingRequest>& request)
{
#ifndef CLOSE_CROS_SUPPORT
	auto method = request->getStartingLine().method;
	if (method == "OPTIONS")
	{
		auto res = OutgoingResponse::createShared(Status::CODE_200, nullptr);
		CROS_FIELD_SETTING(res)
		return res;
	}
#endif
	return nullptr;
}

std::shared_ptr<oatpp::web::server::interceptor::ResponseInterceptor::OutgoingResponse> CrosResponseInterceptor::intercept(const std::shared_ptr<IncomingRequest>& request, const std::shared_ptr<OutgoingResponse>& response)
{
#ifndef CLOSE_CROS_SUPPORT
	CROS_FIELD_SETTING(response)
#endif
	return response;
}

std::shared_ptr<Response> createErrorRespone(std::string message, std::shared_ptr<oatpp::data::mapping::ObjectMapper> mapper) {
	auto error = NoDataJsonVO::createShared();
	error->init(RS_UNAUTHORIZED);
	error->message = message;
	auto response = ResponseFactory::createResponse(Status::CODE_200, error, mapper);
	return response;
}

CheckRequestInterceptor::CheckRequestInterceptor(const std::shared_ptr<oatpp::data::mapping::ObjectMapper>& objectMapper)
{
	m_objectMapper = objectMapper;
}

std::shared_ptr<oatpp::web::server::interceptor::RequestInterceptor::OutgoingResponse> CheckRequestInterceptor::intercept(const std::shared_ptr<IncomingRequest>& request)
{
	auto path = request->getStartingLine().path.toString().getValue("");
	auto method = request->getStartingLine().method.toString().getValue("");
	auto protocol = request->getStartingLine().protocol.toString().getValue("");
	OATPP_LOGD("Interceptor", "%s:%s->%s", protocol.c_str(), method.c_str(), path.c_str());
	// Swagger documentation and server requests are not intercepted
	if (path.find("/swagger/") == 0 || 
		path.find("/api-docs/") == 0 || 
		path.find("/system-kill/") == 0)
	{
		return nullptr;
	}
	// Get request credentials
	oatpp::String token = request->getHeader(API_H_TOKEN);
	if (!token || token->empty()) {
		return createErrorRespone("empty token", m_objectMapper);
	}
    // Parse the raw URL without caching query parameters before routing.
    const auto parameters = oatpp::network::Url::Parser::parseQueryParams(oatpp::String(path));
    // Validate numeric input before the sample query macro converts it.
    const auto route = path.substr(0, path.find('?'));
    if (route == "/app/platform/flow-approval/query-pending")
    {
        {
            const auto value = parameters.get("pageIndex");
            if (value)
            {
                const auto text = value.getValue("");
                const bool digits = !text.empty() && text.size() <= 10 &&
                    std::all_of(text.begin(), text.end(), [](unsigned char c) { return c >= '0' && c <= '9'; });
                const auto number = digits ? std::stoull(text) : 0;
                if (!digits || number < 1 || number > 1000000000)
                {
                    auto error = NoDataJsonVO::createShared();
                    error->init(RS_SERVER_ERROR);
                    error->message = "invalid pageIndex";
                    return ResponseFactory::createResponse(Status::CODE_400, error, m_objectMapper);
                }
            }
        }
        {
            const auto value = parameters.get("pageSize");
            if (value)
            {
                const auto text = value.getValue("");
                const bool digits = !text.empty() && text.size() <= 10 &&
                    std::all_of(text.begin(), text.end(), [](unsigned char c) { return c >= '0' && c <= '9'; });
                const auto number = digits ? std::stoull(text) : 0;
                if (!digits || number < 1 || number > 100)
                {
                    auto error = NoDataJsonVO::createShared();
                    error->init(RS_SERVER_ERROR);
                    error->message = "invalid pageSize";
                    return ResponseFactory::createResponse(Status::CODE_400, error, m_objectMapper);
                }
            }
        }
        {
            const auto value = parameters.get("flowType");
            if (value)
            {
                const auto text = value.getValue("");
                const bool digits = !text.empty() && text.size() <= 10 &&
                    std::all_of(text.begin(), text.end(), [](unsigned char c) { return c >= '0' && c <= '9'; });
                const auto number = digits ? std::stoull(text) : 0;
                if (!digits || number < 0 || number > 4)
                {
                    auto error = NoDataJsonVO::createShared();
                    error->init(RS_SERVER_ERROR);
                    error->message = "invalid flowType";
                    return ResponseFactory::createResponse(Status::CODE_400, error, m_objectMapper);
                }
            }
        }
    }
	return nullptr;
}
