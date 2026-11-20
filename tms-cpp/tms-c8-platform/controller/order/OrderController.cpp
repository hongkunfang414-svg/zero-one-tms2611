/*
 Copyright Zero One Star. All rights reserved.

 @Author: KLK-code
 @Date: 2026/11/20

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
#include "OrderController.h"

namespace
{
    constexpr v_int64 EXAMPLE_DRIVER_ID = 40001;
    constexpr v_int64 EXAMPLE_VEHICLE_ID = 50001;
    constexpr v_int64 EXAMPLE_ORDER_GOODS_ID = 70001;
    constexpr const char* EXAMPLE_UPDATE_TIME = "2026-11-20 09:30:00";
    constexpr v_int32 LOAD_PATH_TYPE = 20;
    constexpr v_int32 UNLOAD_PATH_TYPE = 30;

    oatpp::String formatOrderNo(const oatpp::Int64& orderId)
    {
        return "ORD-" + std::to_string(*orderId);
    }

    void fillOrderExample(OrderAddDTO& order)
    {
        order.shipperId = 20001;
        order.scheduleId = 30001;
        order.businessTypeCode = 10;
        order.containerBusinessTypeId = 1001;
        order.cabinetId = 1101;
        order.areaId = "310115";
        order.distance = 85;
        order.loadTime = "2026-11-21 08:00:00";
        order.unloadTime = "2026-11-21 12:00:00";
        order.latestPackingTime = "2026-11-21 09:00:00";
        order.shipperContact = "Customer Contact";
        order.shipperOrderNumber = "CUSTOMER-20261120-01";
        order.taxPoint = 4;
        order.singleTripReceiveAmount = 1200.00;
        order.singleTripFreightAmount = 850.00;
        order.remark = "Keep dry during transport.";

        auto goods = OrderGoodsDTO::createShared();
        goods->goodsName = "Cartons";
        goods->goodsType = "GENERAL";
        goods->goodsUnit = 1;
        goods->goodsQuantity = 20;
        goods->remark = "Handle with care.";
        order.goods = {goods};

        auto loadPath = OrderPathDTO::createShared();
        loadPath->type = LOAD_PATH_TYPE;
        loadPath->province = "310000";
        loadPath->provinceName = "Shanghai";
        loadPath->city = "310100";
        loadPath->cityName = "Shanghai";
        loadPath->district = "310115";
        loadPath->districtName = "Pudong";
        loadPath->address = "Example Warehouse, Gate 1";
        loadPath->contactName = "Warehouse Contact";
        loadPath->contactPhone = "13800000000";

        auto unloadPath = OrderPathDTO::createShared();
        unloadPath->type = UNLOAD_PATH_TYPE;
        unloadPath->province = "320000";
        unloadPath->provinceName = "Jiangsu";
        unloadPath->city = "320500";
        unloadPath->cityName = "Suzhou";
        unloadPath->district = "320505";
        unloadPath->districtName = "Huqiu";
        unloadPath->address = "Example Distribution Center, Gate 2";
        unloadPath->contactName = "Receiving Contact";
        unloadPath->contactPhone = "13900000000";
        order.paths = {loadPath, unloadPath};
    }

    void fillAssignmentExample(OrderAssignmentVO& assignment, const oatpp::Int64& driverId,
        const oatpp::Int64& vehicleId)
    {
        assignment.waybillId = 60001;
        assignment.waybillNumber = "WB-60001";
        assignment.driverId = driverId;
        assignment.driverName = "Demo Driver";
        assignment.vehicleId = vehicleId;
        assignment.vehicleNumber = u8"\u6CAA" "A00001";
    }

    bool hasPositiveId(const oatpp::Int64& id)
    {
        return id.getValue(0) > 0;
    }

    bool hasText(const oatpp::String& text)
    {
        return text && !text->empty();
    }

    bool hasRequiredOrderFields(const OrderAddDTO& order)
    {
        if (!hasPositiveId(order.shipperId) || !hasPositiveId(order.scheduleId)
            || !order.businessTypeCode.get() || !order.goods || order.goods->empty()
            || !order.paths) {
            return false;
        }

        for (const auto& goods : *order.goods) {
            if (!goods || !hasText(goods->goodsName) || !hasText(goods->goodsType)
                || !goods->goodsUnit.get() || !goods->goodsQuantity.get()) {
                return false;
            }
        }

        bool hasLoadPath = false;
        bool hasUnloadPath = false;
        for (const auto& path : *order.paths) {
            if (!path || !path->type.get() || !hasText(path->province)
                || !hasText(path->city) || !hasText(path->address)) {
                return false;
            }
            hasLoadPath |= *path->type == LOAD_PATH_TYPE;
            hasUnloadPath |= *path->type == UNLOAD_PATH_TYPE;
        }
        return hasLoadPath && hasUnloadPath;
    }
}

OrderDetailQuery::Wrapper OrderController::buildDetailQuery(const Int64& orderId)
{
    auto query = OrderDetailQuery::createShared();
    query->orderId = orderId;
    return query;
}

OrderAddDTO::Wrapper OrderController::createAddExample()
{
    auto dto = OrderAddDTO::createShared();
    fillOrderExample(*dto.get());
    return dto;
}

OrderModifyDTO::Wrapper OrderController::createModifyExample()
{
    auto dto = OrderModifyDTO::createShared();
    fillOrderExample(*dto.get());
    dto->orderId = EXAMPLE_ORDER_ID;
    dto->updateTime = EXAMPLE_UPDATE_TIME;
    dto->goods->front()->orderGoodsId = EXAMPLE_ORDER_GOODS_ID;
    return dto;
}

OrderAssignDriverDTO::Wrapper OrderController::createAssignDriverExample()
{
    auto dto = OrderAssignDriverDTO::createShared();
    dto->orderId = EXAMPLE_ORDER_ID;
    dto->driverId = EXAMPLE_DRIVER_ID;
    dto->vehicleId = EXAMPLE_VEHICLE_ID;
    return dto;
}

OrderDetailJsonVO::Wrapper OrderController::createOrderDetailExample(const Int64& orderId)
{
    auto detail = OrderDetailVO::createShared();
    fillOrderExample(*detail.get());
    detail->orderId = orderId;
    detail->orderNo = formatOrderNo(orderId);
    detail->status = 10;
    detail->statusName = ZH_WORDS_GETTER("order.example.status-name");
    detail->scheduleFlag = 1;
    detail->shipperName = "Demo Shipper";
    detail->scheduleName = "Demo Dispatcher";
    detail->updateTime = EXAMPLE_UPDATE_TIME;
    detail->goods->front()->orderGoodsId = EXAMPLE_ORDER_GOODS_ID;

    auto cost = OrderCostVO::createShared();
    cost->orderCostId = 80001;
    cost->costItemId = 81001;
    cost->costItemType = 1;
    cost->category = 1;
    cost->costItemName = "Loading fee";
    cost->costAmount = 100.00;
    detail->costs = {cost};

    auto assignment = OrderAssignmentVO::createShared();
    fillAssignmentExample(*assignment.get(), EXAMPLE_DRIVER_ID, EXAMPLE_VEHICLE_ID);
    detail->assignments = {assignment};

    auto result = OrderDetailJsonVO::createShared();
    result->success(detail);
    return result;
}

OrderIdentityJsonVO::Wrapper OrderController::createOrderIdentityExample(const Int64& orderId)
{
    auto order = OrderIdentityVO::createShared();
    order->orderId = orderId;
    order->orderNo = formatOrderNo(orderId);
    auto result = OrderIdentityJsonVO::createShared();
    result->success(order);
    return result;
}

OrderAssignDriverJsonVO::Wrapper OrderController::createOrderAssignDriverExample(
    const OrderAssignDriverDTO::Wrapper& dto)
{
    auto assignment = OrderAssignDriverVO::createShared();
    fillAssignmentExample(*assignment.get(), dto->driverId, dto->vehicleId);
    assignment->orderId = dto->orderId;
    assignment->scheduleFlag = 1;
    auto result = OrderAssignDriverJsonVO::createShared();
    result->success(assignment);
    return result;
}

OrderDetailJsonVO::Wrapper OrderController::execQueryOneOrder(const OrderDetailQuery::Wrapper& query)
{
    if (hasPositiveId(query->orderId)) {
        return createOrderDetailExample(query->orderId);
    }
    auto result = OrderDetailJsonVO::createShared();
    result->init(nullptr, RS_PARAMS_INVALID);
    return result;
}

OrderIdentityJsonVO::Wrapper OrderController::execAddOrder(const OrderAddDTO::Wrapper& dto)
{
    if (hasRequiredOrderFields(*dto.get())) {
        return createOrderIdentityExample(EXAMPLE_ORDER_ID);
    }
    auto result = OrderIdentityJsonVO::createShared();
    result->init(nullptr, RS_PARAMS_INVALID);
    return result;
}

OrderIdentityJsonVO::Wrapper OrderController::execModifyOrder(const OrderModifyDTO::Wrapper& dto)
{
    if (hasPositiveId(dto->orderId) && hasRequiredOrderFields(*dto.get())) {
        return createOrderIdentityExample(dto->orderId);
    }
    auto result = OrderIdentityJsonVO::createShared();
    result->init(nullptr, RS_PARAMS_INVALID);
    return result;
}

OrderAssignDriverJsonVO::Wrapper OrderController::execAssignDriver(const OrderAssignDriverDTO::Wrapper& dto)
{
    if (hasPositiveId(dto->orderId) && hasPositiveId(dto->driverId) && hasPositiveId(dto->vehicleId)) {
        return createOrderAssignDriverExample(dto);
    }
    auto result = OrderAssignDriverJsonVO::createShared();
    result->init(nullptr, RS_PARAMS_INVALID);
    return result;
}
