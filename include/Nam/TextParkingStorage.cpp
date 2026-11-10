#include "TextParkingStorage.h"
#include <fstream>
#include <stdexcept>


// Khởi tạo TextParkingStorage với đường dẫn tới file lưu trữ.
TextParkingStorage::TextParkingStorage(const string path) : filePath(path) {}

// Đọc toàn bộ dữ liệu từ file lưu trữ và trả về một ParkingSnapshot.
ParkingSnapshot TextParkingStorage::load() {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("FileAccessError: Cannot open file for reading.");
    }

    ParkingSnapshot snapshot;

    file.close();

    return snapshot;    
}

// Ghi toàn bộ snapshot ra file lưu trữ.
void TextParkingStorage::save(const ParkingSnapshot& snapshot) {
    std::ofstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("FileAccessError: Cannot open file for writing.");
    }

    file.close();
}