#ifndef PARKING_ITICKETSTORAGE_H
#define PARKING_ITICKETSTORAGE_H

#include <vector>
#include "Ticket.h"

// Tách khỏi IParkingStorage (ISP): lưu cấu hình chỗ và lưu lịch sử vé là
// hai trách nhiệm khác nhau, thay đổi vì lý do khác nhau.
class ITicketStorage {
public:
    virtual ~ITicketStorage() = default;
    // File chưa tồn tại: trả danh sách rỗng.
    // Dữ liệu sai: InvalidDataError; lỗi mở/đọc/ghi file: FileAccessError.
    virtual std::vector<Ticket> load() = 0;
    // Chỉ nhận vé Completed. Ghi thất bại không làm hỏng file cũ.
    virtual void save(const std::vector<Ticket>& completed) = 0;
};

#endif // PARKING_ITICKETSTORAGE_H
