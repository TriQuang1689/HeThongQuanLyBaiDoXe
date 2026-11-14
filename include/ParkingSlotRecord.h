#ifndef PARKING_PARKINGSLOTRECORD_H
#define PARKING_PARKINGSLOTRECORD_H

#include <string>
#include "Types.h"

// Chỉ là dữ liệu cấu hình file. Không chứa con trỏ hoặc trạng thái có xe.
// Giá trị mặc định không thay thế việc kiểm tra đủ các trường khi đọc file.
struct ParkingSlotRecord {
    std::string slotId;
    VehicleType allowedType{VehicleType::Motorbike};
    bool enabled{true};
};

#endif // PARKING_PARKINGSLOTRECORD_H
