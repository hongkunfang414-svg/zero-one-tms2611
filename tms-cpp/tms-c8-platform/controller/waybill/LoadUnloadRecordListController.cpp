/*
 Copyright Zero One Star. All rights reserved.
 @Author: w
 @Date: 2026/11/21
 Licensed under the Apache License, Version 2.0 (the "License");
*/
#include "stdafx.h"
#include "LoadUnloadRecordListController.h"

LoadUnloadRecordListJsonVO::Wrapper
LoadUnloadRecordListController::execQueryLoadUnloadRecordList(
    const LoadUnloadRecordListQuery::Wrapper& query)
{
    auto item = LoadUnloadRecordListItemDTO::createShared();
    item->voucherId = 20001;
    item->type = query->type;
    item->location = "Shanghai Port";
    item->operateTime = "2026-11-21 09:30:00";

    auto data = LoadUnloadRecordListDTO::createShared();
    data->rows->push_back(item);
    auto result = LoadUnloadRecordListJsonVO::createShared();
    result->success(data);
    return result;
}
