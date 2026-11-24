/*
 Copyright Zero One Star. All rights reserved.
 @Author: w
 @Date: 2026/11/21
 Licensed under the Apache License, Version 2.0 (the "License");
*/
#include "stdafx.h"
#include "WaybillDetailController.h"

WaybillDetailJsonVO::Wrapper WaybillDetailController::execQueryWaybillDetail(
    const WaybillDetailQuery::Wrapper& query)
{
    auto data = WaybillDetailDTO::createShared();
    data->waybillId = query->waybillId;
    data->waybillNumber = "WB-20261121-001";
    data->waybillStatus = 2;
    data->routeName = "Shanghai-Ningbo";
    data->leadSealNumber = "SEAL-20261121-001";
    data->driverName = "Sample Driver";
    data->vehicleNumber = "HuA12345";

    auto result = WaybillDetailJsonVO::createShared();
    result->success(data);
    return result;
}
