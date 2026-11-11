#include <utility>
#include <string>

#include "Type.h"
#include "Car.h"

Car::Car(std::string plate, std::string owner)
    : Vehicle{std::move(plate), std::move(owner)} {}
// lấy kiểu
VehicleType Car::getType() const {
    return VehicleType::Car;
}
// đơn giá (đ/h)
Money Car::getHourlyRate() const {
    return 15000;
}