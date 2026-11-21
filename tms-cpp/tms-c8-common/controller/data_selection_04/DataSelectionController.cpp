#include "controller/data_selection/DataSelectionController.h"

// Stub implementations: return sample data so endpoints run and Swagger can be verified.
// TODO(Service phase): call service to query t_area / t_shipper / t_driver / t_vehicle

AreaJsonVO::Wrapper DataSelectionController::execQueryAreaChildren(const AreaQuery::Wrapper& query) {
    auto vo = AreaJsonVO::createShared();
    auto list = oatpp::List<oatpp::Object<AreaVO>>::createShared();
    // Sample: parentCode 0 returns top-level areas (Beijing)
    list->push_back(AreaVO::createShared());
    vo->data = list;
    return vo;
}

ShipperJsonVO::Wrapper DataSelectionController::execQueryShipperPage(const ShipperQuery::Wrapper& query) {
    auto page = ShipperPageVO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->addData(ShipperVO::createShared());
    page->total = 1;
    page->calcPages();
    auto vo = ShipperJsonVO::createShared();
    vo->data = page;
    return vo;
}

DriverJsonVO::Wrapper DataSelectionController::execQueryDriverPage(const DriverQuery::Wrapper& query) {
    auto page = DriverPageVO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->addData(DriverVO::createShared());
    page->total = 1;
    page->calcPages();
    auto vo = DriverJsonVO::createShared();
    vo->data = page;
    return vo;
}

VehicleJsonVO::Wrapper DataSelectionController::execQueryVehiclePage(const VehicleQuery::Wrapper& query) {
    auto page = VehiclePageVO::createShared();
    page->pageIndex = query->pageIndex;
    page->pageSize = query->pageSize;
    page->addData(VehicleVO::createShared());
    page->total = 1;
    page->calcPages();
    auto vo = VehicleJsonVO::createShared();
    vo->data = page;
    return vo;
}
