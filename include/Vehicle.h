#ifndef PARKING_VEHICLE_H
#define PARKING_VEHICLE_H

#include <string>
#include "Types.h"

class Vehicle {
private:
    std::string licensePlate;
    std::string ownerName;

public:
    // Invariant: biển số và tên chủ xe không rỗng/không chỉ có khoảng trắng,
    // nếu sai ném InvalidDataError. Không biến đổi dữ liệu nhập.
    Vehicle(std::string plate, std::string owner);
    virtual ~Vehicle() = default;

    std::string getLicensePlate() const;
    std::string getOwnerName() const;
    virtual VehicleType getType() const = 0;
    virtual Money getHourlyRate() const = 0;
};

#endif // PARKING_VEHICLE_H
