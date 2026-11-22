#ifndef _DS_QRY_WRP_H_
#define _DS_QRY_WRP_H_

#include "oatpp/core/macro/codegen.hpp"

using namespace oatpp;

#include OATPP_CODEGEN_BEGIN(DTO)

class AreaQuery : public oatpp::DTO {
    DTO_INIT(AreaQuery, DTO)
        DTO_FIELD(String, parentCode) = "0";
    DTO_FIELD(String, areaName) = "";
};

class ShipperQuery : public oatpp::DTO {
    DTO_INIT(ShipperQuery, DTO)
        DTO_FIELD(String, consignor) = "";
    DTO_FIELD(UInt64, pageIndex) = 1;
    DTO_FIELD(UInt64, pageSize) = 10;
};

class DriverQuery : public oatpp::DTO {
    DTO_INIT(DriverQuery, DTO)
        DTO_FIELD(String, driverName) = "";
    DTO_FIELD(UInt64, pageIndex) = 1;
    DTO_FIELD(UInt64, pageSize) = 10;
};

class VehicleQuery : public oatpp::DTO {
    DTO_INIT(VehicleQuery, DTO)
        DTO_FIELD(String, vehicleNumber) = "";
    DTO_FIELD(UInt64, pageIndex) = 1;
    DTO_FIELD(UInt64, pageSize) = 10;
};

#include OATPP_CODEGEN_END(DTO)

#endif
