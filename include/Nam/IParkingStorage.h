#pragma once

#include "ParkingSnapshot.h"

class IParkingStorage {
public:
    // hàm huỷ ảo để bảo đảm huỷ các đối tượng đúng cách
    virtual ~IParkingStorage() = default;

    // Đọc toàn bộ dữ liệu từ nơi lưu trữ và trả về  một ParkingSnapshot.
    virtual ParkingSnapshot load() = 0;

    // Ghi toàn bộ snapshot ra nơi lưu trữ.
    virtual void save(const ParkingSnapshot& snapshot) = 0;
};