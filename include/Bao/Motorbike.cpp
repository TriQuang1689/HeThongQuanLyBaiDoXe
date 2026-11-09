#include <utility>
#include <string>

#include "Type.h"
#include "Motorbike.h"

Motorbike::Motorbike(std::string plate, std::string owner)
    : Vehicle{std::move(plate), std::move(owner)} {}
// lấy kiểu
VehicleType Motorbike::getType() const {
    return VehicleType::Motorbike;
}
// đơn giá (đ/h)
Money Motorbike::getHourlyRate() const {
    return 5000;
}