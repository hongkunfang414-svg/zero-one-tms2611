/*
 Copyright Zero One Star. All rights reserved.

 @Author: erstwhile
 @Date: 2026/11/22 14:25:00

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
#include "CarouselListController.h"

CarouselListJsonVO::Wrapper CarouselListController::execQueryCarouselList(
    const CarouselListQuery::Wrapper& query)
{
    // Stub data: the service layer will query the carousel table by type.
    (void)query;
    auto item = CarouselListItemDTO::createShared();
    item->picId = 30001;
    item->title = "Sample Carousel";
    item->imageUrl = "https://example.com/carousel/30001.png";
    item->sequence = 1;

    auto data = CarouselListDTO::createShared();
    data->rows->push_back(item);
    auto result = CarouselListJsonVO::createShared();
    result->success(data);
    return result;
}
