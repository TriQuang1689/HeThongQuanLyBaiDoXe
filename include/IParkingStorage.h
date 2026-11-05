#pragma once

#include "ParkingSnapshot.h"

class IParkingStorage {
public:
    virtual ~IParkingStorage() = default;

    // Đọc toàn bộ dữ liệu từ nơi lưu trữ.
    // Ném FileAccessError nếu không mở được nguồn dữ liệu.
    // Ném InvalidDataError nếu dữ liệu sai định dạng.
    virtual ParkingSnapshot load() = 0;

    // Ghi toàn bộ snapshot ra nơi lưu trữ.
    // Ném FileAccessError nếu không ghi được.
    virtual void save(const ParkingSnapshot& snapshot) = 0;
};