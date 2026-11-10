#pragma once

#include <iostream>
#include <string>

#include "IParkingStorage.h"
using namespace std;

class TextParkingStorage : public IParkingStorage {
public:
    // Khởi tạo TextParkingStorage với đường dẫn tới file lưu trữ.
    explicit TextParkingStorage(const string path);

    // Đọc toàn bộ dữ liệu từ file lưu trữ và trả về một ParkingSnapshot.
    ParkingSnapshot load() override;

    // Ghi toàn bộ snapshot ra file lưu trữ.
    void save(const ParkingSnapshot& snapshot) override;

private:
    string filePath;
};