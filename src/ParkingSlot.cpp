#include <utility>

#include "ParkingSlot.h"
#include "Exceptions.h"

namespace {
    void checkValidType(VehicleType type) {
        if (type != VehicleType::Motorbike && type != VehicleType::Car && type != VehicleType::Truck)
            throw InvalidDataError("Loai xe khong hop le!");
    }
}

ParkingSlot::ParkingSlot(std::string id, VehicleType type)
    :   slotId{std::move(id)}, allowedType{type} {checkValidType(type);}

std::string ParkingSlot::getSlotId() const {
    return slotId;
}

VehicleType ParkingSlot::getAllowedType() const {
    return allowedType;
}

bool ParkingSlot::isEnabled() const {
    return enabled;
}
//Kiểm tra chỗ trống và đang bật
bool ParkingSlot::isAvailable() const {
    if (currentVehicle == nullptr && enabled == true)
        return true;
    else 
        return false;
}
//Lấy xe trong chỗ
const Vehicle* ParkingSlot::getCurrentVehicle() const {
    return currentVehicle;
}
//Kiểm tra có thể đỗ xe hay không
bool ParkingSlot::canAccept(const Vehicle& vehicle) const {
    if (isAvailable() && vehicle.getType() == allowedType)
        return true;
    else
        return false;
}
//Đỗ xe vào chỗ, không cho vào nếu đã có xe
void ParkingSlot::assignVehicle(Vehicle& vehicle) {
    if (!canAccept(vehicle))
        throw InvalidDataError("Cho dang co xe, khong the cho xe moi vao!");
    currentVehicle = &vehicle;
}
//Cho xe ra khỏi chỗ
void ParkingSlot::releaseVehicle() {
        currentVehicle = nullptr;
}
//Bật, tắt chỗ
void ParkingSlot::setEnabled(bool value) {
    if (currentVehicle == nullptr)
        throw InvalidDataError("Cho dang co xe, khong the tat!");
    enabled = value;
}
//Thay đổi loại xe được đỗ ở chỗ
void ParkingSlot::changeAllowedType(VehicleType type) {
    checkValidType(type);
    if (currentVehicle != nullptr)
        throw InvalidDataError("Cho dang co xe, khong the doi loai!");
    allowedType = type;
}