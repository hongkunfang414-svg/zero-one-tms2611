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

#include <cstdint>
#include "domain/dto/PayloadDTO.h"

#include "domain/dto/order/OrderLookupDTO.h"
#include "domain/query/order/GoodsLookupQuery.h"
#include "domain/query/order/OrderListQuery.h"

class OrderLookupService
{
public:
	enum class Scope { OrderList, FormOptions };
	static bool canQuery(const PayloadDTO& payload, Scope scope);

	oatpp::List<BusinessTypeOptionDTO::Wrapper> listBusinessTypes(std::uint64_t enterpriseId) const;
	oatpp::List<CabinetTypeOptionDTO::Wrapper> listCabinetTypes(std::uint64_t enterpriseId) const;
	GoodsPageDTO::Wrapper listGoods(std::uint64_t enterpriseId, const GoodsLookupQuery::Wrapper& query) const;
	OrderPageDTO::Wrapper listOrders(std::uint64_t enterpriseId, const OrderListQuery::Wrapper& query) const;
};
