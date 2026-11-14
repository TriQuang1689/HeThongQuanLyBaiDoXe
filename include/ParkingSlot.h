#ifndef PARKING_PARKINGSLOT_H
#define PARKING_PARKINGSLOT_H

#include <string>
#include "Types.h"

class Vehicle;

class ParkingSlot {
private:
    std::string slotId;
    VehicleType allowedType;
    bool enabled{true};
    Vehicle* currentVehicle{nullptr}; // Không sở hữu, không delete xe.

public:
    // Invariant: id không rỗng, không chứa khoảng trắng hay dấu phẩy
    // (id được ghi ra file); sai thì ném InvalidDataError.
    ParkingSlot(std::string id, VehicleType type);

    std::string getSlotId() const;
    VehicleType getAllowedType() const;
    bool isEnabled() const;
    bool isAvailable() const; // enabled && currentVehicle == nullptr.
    const Vehicle* getCurrentVehicle() const;
    bool canAccept(const Vehicle& vehicle) const;

    // Kiểm tra hợp lệ trước khi gán; thất bại không đổi chỗ.
    void assignVehicle(Vehicle& vehicle);
    // Chỉ gỡ con trỏ, không hủy xe, không ném ngoại lệ.
    void releaseVehicle() noexcept;
    // Không tắt hoặc đổi loại chỗ đang có xe.
    void setEnabled(bool value);
    void changeAllowedType(VehicleType type);
};

#endif // PARKING_PARKINGSLOT_H
