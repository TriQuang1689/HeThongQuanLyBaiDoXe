#ifndef PARKING_EXCEPTIONS_H
#define PARKING_EXCEPTIONS_H

#include <stdexcept>
#include <string>

// Dữ liệu sai: biển số rỗng, id chỗ trùng, giờ ra trước giờ vào, dòng file hỏng...
class InvalidDataError : public std::runtime_error {
public:
    explicit InvalidDataError(const std::string& message)
        : std::runtime_error(message) {}
};

// Lỗi mở/đọc/ghi file.
class FileAccessError : public std::runtime_error {
public:
    explicit FileAccessError(const std::string& message)
        : std::runtime_error(message) {}
};

// Không còn chỗ trống phù hợp cho loại xe (check-in).
class LotFullError : public std::runtime_error {
public:
    explicit LotFullError(const std::string& message)
        : std::runtime_error(message) {}
};

// Mã vé không tồn tại hoặc vé đã đóng (check-out).
class InvalidTicketError : public std::runtime_error {
public:
    explicit InvalidTicketError(const std::string& message)
        : std::runtime_error(message) {}
};

#endif // PARKING_EXCEPTIONS_H
