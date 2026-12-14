/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/21 21:50:00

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
#include "OrderLookupController.h"
#include "service/order/OrderLookupService.h"

#include <openssl/asn1.h>
#include <algorithm>
#include <charconv>
#include <stdexcept>

namespace
{
using oatpp::web::protocol::http::QueryParams;

// Reject incomplete sequences, overlong encodings and non-scalar values before querying MySQL.
bool validQueryText(const std::string& text)
{
	const auto bytes = reinterpret_cast<const unsigned char*>(text.data());
	for (std::size_t i = 0; i < text.size();)
	{
		unsigned long code = 0;
		const int available = static_cast<int>((std::min)(text.size() - i, std::size_t{4}));
		const int length = UTF8_getc(bytes + i, available, &code);
		if (length <= 0 || code == 0 || (code >= 0xd800 && code <= 0xdfff) || code > 0x10ffff)
		{
			return false;
		}
		i += length;
	}
	return true;
}

std::string readText(const QueryParams& params, const char* name)
{
	const auto raw = params.get(name);
	if (!raw)
	{
		return {};
	}
	std::string text;
	text.reserve(raw->size());
	for (std::size_t i = 0; i < raw->size(); ++i)
	{
		const char ch = (*raw)[i];
		if (ch != '%')
		{
			text.push_back(ch == '+' ? ' ' : ch);
			continue;
		}
		if (raw->size() - i < 3)
		{
			throw std::invalid_argument(name);
		}
		const auto digits = raw->data() + i + 1;
		unsigned byte = 0;
		const auto parsed = std::from_chars(digits, digits + 2, byte, 16);
		if (parsed.ec != std::errc{} || parsed.ptr != digits + 2)
		{
			throw std::invalid_argument(name);
		}
		text.push_back(static_cast<char>(byte));
		i += 2;
	}
	if (!validQueryText(text))
	{
		throw std::invalid_argument(name);
	}
	return text;
}

// Older mobile clients send keywords/status. Reject contradictory filters instead of broadening a query.
std::string readOrderFilter(const QueryParams& params, const char* name, const char* alias)
{
	if (!params.get(alias))
	{
		return readText(params, name);
	}
	const auto legacy = readText(params, alias);
	if (params.get(name) && readText(params, name) != legacy)
	{
		throw std::invalid_argument(name);
	}
	return legacy;
}

void readPageValue(const QueryParams& params, const char* name, oatpp::UInt64& value)
{
	if (!params.get(name))
	{
		return;
	}
	const auto text = readText(params, name);
	std::uint64_t number = 0;
	const auto end = text.data() + text.size();
	const auto parsed = std::from_chars(text.data(), end, number);
	if (parsed.ec != std::errc{} || parsed.ptr != end || number == 0)
	{
		throw std::invalid_argument(name);
	}
	value = number;
}

void readPagination(const QueryParams& params, PageQuery& query)
{
	readPageValue(params, "pageIndex", query.pageIndex);
	readPageValue(params, "pageSize", query.pageSize);
	if (query.pageSize.getValue(0) > 100)
	{
		throw std::invalid_argument("pageSize");
	}
}
}

void OrderLookupController::describePagination(oatpp::web::server::api::Endpoint::Info& info)
{
	auto& pageIndex = info.queryParams["pageIndex"];
	pageIndex.description = ZH_WORDS_GETTER("order.list-field.pageIndex");
	pageIndex.required = false;
	auto& pageSize = info.queryParams["pageSize"];
	pageSize.description = ZH_WORDS_GETTER("order.list-field.pageSize");
	pageSize.required = false;
}

void OrderLookupController::describeErrors(oatpp::web::server::api::Endpoint::Info& info)
{
	info.responses.at(Status::CODE_200).description = ZH_WORDS_GETTER("order.lookup-response.http-200");
	info.addResponse<NoDataJsonVO::Wrapper>(Status::CODE_400, "application/json",
		ZH_WORDS_GETTER("order.lookup-response.http-400"));
	info.addResponse<NoDataJsonVO::Wrapper>(Status::CODE_403, "application/json",
		ZH_WORDS_GETTER("order.lookup-response.http-403"));
	info.addResponse<NoDataJsonVO::Wrapper>(Status::CODE_500, "application/json",
		ZH_WORDS_GETTER("order.lookup-response.http-500"));
}

#ifdef _RELEASE_DOC_
void OrderLookupController::appendResponseExample(oatpp::String& description, const oatpp::Void& example)
{
	// The bundled Swagger generator preserves endpoint descriptions.
	// Qualify the mapper types explicitly: unqualified names would resolve to the
	// controller member functions inherited from ApiController.
	auto config = oatpp::parser::json::mapping::Serializer::Config::createShared();
	config->useBeautifier = true;
	const auto mapper = oatpp::parser::json::mapping::ObjectMapper::createShared(
		config, oatpp::parser::json::mapping::Deserializer::Config::createShared());
	const auto json = mapper->writeToString(example);
	description = *description + "\n\n```json\n" + *json + "\n```";
}
#endif

template<class VO, class Read>
std::shared_ptr<OrderLookupController::OutgoingResponse> OrderLookupController::respondToLookup(
	const PayloadDTO& payload, OrderLookupService::Scope scope, Read read)
{
	auto result = VO::createShared();
	try
	{
#ifndef _RELEASE_DOC_
		if (!OrderLookupService::canQuery(payload, scope))
		{
			result->setStatus(RS_FORBIDDEN);
			return createDtoResponse(Status::CODE_403, result);
		}
#else
		(void)scope;
#endif
		result->success(read(payload.getEnterpriseIdUInt64()));
		return createDtoResponse(Status::CODE_200, result);
	}
	catch (const std::invalid_argument& error)
	{
		result->setStatus(RS_PARAMS_INVALID);
		result->message = result->message.getValue({}) + " (" + error.what() + ")";
		return createDtoResponse(Status::CODE_400, result);
	}
	catch (const std::exception& error)
	{
		OATPP_LOGE("OrderLookupController", "Order lookup failed: %s", error.what());
		result->setStatus(RS_SERVER_ERROR);
		return createDtoResponse(Status::CODE_500, result);
	}
}

std::shared_ptr<OrderLookupController::OutgoingResponse> OrderLookupController::execQueryBusinessTypes(
	const PayloadDTO& payload)
{
	return respondToLookup<BusinessTypesJsonVO>(payload, OrderLookupService::Scope::FormOptions,
		[](std::uint64_t enterpriseId)
	{
		return OrderLookupService().listBusinessTypes(enterpriseId);
	});
}

std::shared_ptr<OrderLookupController::OutgoingResponse> OrderLookupController::execQueryCabinetTypes(
	const PayloadDTO& payload)
{
	return respondToLookup<CabinetTypesJsonVO>(payload, OrderLookupService::Scope::FormOptions,
		[](std::uint64_t enterpriseId)
	{
		return OrderLookupService().listCabinetTypes(enterpriseId);
	});
}

std::shared_ptr<OrderLookupController::OutgoingResponse> OrderLookupController::execQueryGoods(
	const PayloadDTO& payload, const QueryParams& params)
{
	return respondToLookup<GoodsPageJsonVO>(payload, OrderLookupService::Scope::FormOptions,
		[&](std::uint64_t enterpriseId)
	{
		auto query = GoodsLookupQuery::createShared();
		readPagination(params, *query.get());
		query->goodsKeyword = readText(params, "goodsKeyword");
		return OrderLookupService().listGoods(enterpriseId, query);
	});
}

std::shared_ptr<OrderLookupController::OutgoingResponse> OrderLookupController::execQueryOrders(
	const PayloadDTO& payload, const QueryParams& params)
{
	return respondToLookup<OrdersPageJsonVO>(payload, OrderLookupService::Scope::OrderList,
		[&](std::uint64_t enterpriseId)
	{
		auto query = OrderListQuery::createShared();
		readPagination(params, *query.get());
		query->orderKeyword = readOrderFilter(params, "orderKeyword", "keywords");
		query->transportTypes = readText(params, "transportTypes");
		query->statuses = readOrderFilter(params, "statuses", "status");
		query->createdDate = readText(params, "createdDate");
		return OrderLookupService().listOrders(enterpriseId, query);
	});
}
