/*  Copyright Zero One Star. All rights reserved.  @Author: awei  @Date: 2022/12/03 14:58:34  Licensed under the Apache License, Version 2.0 (the "License");  you may not use this file except in compliance with the License.  You may obtain a copy of the License at 	  https://www.apache.org/licenses/LICENSE-2.0  Unless required by applicable law or agreed to in writing, software  distributed under the License is distributed on an "AS IS" BASIS,  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the License for the specific language governing permissions and  limitations under the License. */
#include "stdafx.h"
#include "Router.h"
#include "ApiHelper.h"
#include "controller/mine/feedback_controller.hpp"
#include "controller/oilcard/OilCardController.h"
#include "controller/mine/agreement_controller.hpp"
#include "controller/driverbank/DriverBankController.h"
#include "controller/employee/EmployeeController.h"
#include "controller/file/FileController.h"
#include "file/FileController.h"
#include "notice/NoticeController.h"
#include "controller/data_selection/DataSelectionController.h"
#include "controller/home/CarouselListController.h"
#include "controller/waybill/WaybillDetailController.h"
#include "controller/waybill/LoadUnloadRecordListController.h"
#include "controller/waybill/LoadUnloadDetailController.h"
#include "controller/waybill/AddLoadUnloadController.h"
#include "controller/waybill/ModifyLoadUnloadController.h"
#include "controller/waybill/ModifyLeadSealController.h"
// If the macro for disabling Swagger documentation is defined
#ifdef CLOSE_SWAGGER_DOC
// Simplified controller binding macro
#define ROUTER_SIMPLE_BIND(__CLASS__) router->addController(__CLASS__::createShared())
#else
// Simplified controller binding macro (with Swagger support)
#define ROUTER_SIMPLE_BIND(__CLASS__) BIND_CONTROLLER(docEndpoints, router, __CLASS__)
#endif
Router::Router(Endpoints* docEndpoints, HttpRouter* router) {
	this->docEndpoints = docEndpoints;
	this->router = router;
}
void Router::initRouter() {
	// #TIP: Add system extension route definitions below
	ROUTER_SIMPLE_BIND(FeedbackController);
	ROUTER_SIMPLE_BIND(AgreementController);

	// Bind oil card name list endpoint
	ROUTER_SIMPLE_BIND(OilCardController);
	// Bind driver bank card name list endpoint
	ROUTER_SIMPLE_BIND(DriverBankController);
	// Bind employee name list endpoint
	ROUTER_SIMPLE_BIND(EmployeeController);
	// Bind file URL query endpoint
	ROUTER_SIMPLE_BIND(FileController);
	ROUTER_SIMPLE_BIND(NoticeController);
	// Bind the merged data selection endpoints (area/shipper/driver/vehicle/trailer/fleet/car-cost-category)
	ROUTER_SIMPLE_BIND(DataSelectionController);
	// Bind the home page carousel list endpoint
	ROUTER_SIMPLE_BIND(CarouselListController);
	// Bind the waybill public endpoints (detail / load-unload / lead seal)
	ROUTER_SIMPLE_BIND(WaybillDetailController);
	ROUTER_SIMPLE_BIND(LoadUnloadRecordListController);
	ROUTER_SIMPLE_BIND(LoadUnloadDetailController);
	ROUTER_SIMPLE_BIND(AddLoadUnloadController);
	ROUTER_SIMPLE_BIND(ModifyLoadUnloadController);
	ROUTER_SIMPLE_BIND(ModifyLeadSealController);
}

