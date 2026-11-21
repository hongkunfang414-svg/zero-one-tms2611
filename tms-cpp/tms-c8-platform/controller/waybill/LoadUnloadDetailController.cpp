/*
 Copyright Zero One Star. All rights reserved.
 @Author: w
 @Date: 2026/11/21
 Licensed under the Apache License, Version 2.0 (the "License");
*/
#include "stdafx.h"
#include "LoadUnloadDetailController.h"

LoadUnloadDetailJsonVO::Wrapper LoadUnloadDetailController::execQueryLoadUnloadDetail(
    const LoadUnloadDetailQuery::Wrapper& query)
{
    auto data = LoadUnloadDetailDTO::createShared();
    data->voucherId = query->voucherId;
    data->waybillId = 10001;
    data->type = 1;
    data->location = "Shanghai Port";
    data->longitude = "121.473701";
    data->latitude = "31.230416";
    data->attachment = "waybill/voucher/20001.jpg";
    data->operateTime = "2026-11-21 09:30:00";

    auto result = LoadUnloadDetailJsonVO::createShared();
    result->success(data);
    return result;
}
