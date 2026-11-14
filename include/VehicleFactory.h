#ifndef PARKING_VEHICLEFACTORY_H
#define PARKING_VEHICLEFACTORY_H

#include <memory>
#include <string>
#include "Vehicle.h"

class VehicleFactory {
public:
    // Trả xe mới và chuyển quyền sở hữu cho bên gọi.
    // Loại không hợp lệ: ném InvalidDataError.
    static std::unique_ptr<Vehicle> create(
        VehicleType type, std::string plate, std::string owner);
};

#endif // PARKING_VEHICLEFACTORY_H
