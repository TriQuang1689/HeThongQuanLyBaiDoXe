#include <utility>
#include <string>

#include "Type.h"
#include "Truck.h"

Truck::Truck(std::string plate, std::string owner)
    : Vehicle{std::move(plate), std::move(owner)} {}
// lấy kiểu
VehicleType Truck::getType() const {
    return VehicleType::Truck;
}
// đơn giá (đ/h)
Money getHourlyRate() {
    return 25000;
}