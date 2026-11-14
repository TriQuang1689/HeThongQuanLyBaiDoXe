#ifndef PARKING_IPARKINGSTORAGE_H
#define PARKING_IPARKINGSTORAGE_H

#include <vector>
#include "ParkingSlotRecord.h"

class IParkingStorage {
public:
    virtual ~IParkingStorage() = default;
    // Đọc/ghi cấu hình chỗ. Dữ liệu sai: InvalidDataError;
    // lỗi mở/đọc/ghi file: FileAccessError.
    virtual std::vector<ParkingSlotRecord> load() = 0;
    virtual void save(const std::vector<ParkingSlotRecord>& slots) = 0;
};

#endif // PARKING_IPARKINGSTORAGE_H
