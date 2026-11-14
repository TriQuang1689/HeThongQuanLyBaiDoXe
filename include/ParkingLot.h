#ifndef PARKING_PARKINGLOT_H
#define PARKING_PARKINGLOT_H

#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "Types.h"
#include "Ticket.h"
#include "HistoryFilter.h"

class Vehicle;
class ParkingSlot;

class ParkingLot {
private:
    std::vector<ParkingSlot*> slots; // Tham chiếu chỗ do ParkingApp sở hữu.
    // Xe đang đỗ, khóa theo biển số: tra cứu và chống trùng xe O(1).
    std::unordered_map<std::string, std::unique_ptr<Vehicle>> activeVehicles;
    std::vector<Ticket> tickets; // Cả Active và Completed (kể cả nạp từ file).
    unsigned long long nextTicketId{1};

    ParkingSlot* findAvailableSlot(VehicleType type);
    ParkingSlot& requireSlot(const std::string& slotId); // không có: InvalidDataError

public:
    // Định nghĩa ở .cpp, nơi đã include Vehicle.h.
    ParkingLot();
    ~ParkingLot();

    ParkingLot(const ParkingLot&) = delete;
    ParkingLot& operator=(const ParkingLot&) = delete;
    ParkingLot(ParkingLot&&) = delete;
    ParkingLot& operator=(ParkingLot&&) = delete;

    // Trùng id: InvalidDataError. Hủy đăng ký chỗ đang có xe: InvalidDataError.
    void registerSlot(ParkingSlot& slot);
    void unregisterSlot(const std::string& slotId);
    void changeSlotType(const std::string& slotId, VehicleType type);
    void setSlotEnabled(const std::string& slotId, bool enabled);

    // Tìm không thấy trả nullptr.
    const ParkingSlot* findSlot(const std::string& slotId) const;
    std::vector<const ParkingSlot*> getSlots() const;
    const Vehicle* findVehicle(const std::string& plate) const;
    const Ticket* findTicket(const std::string& ticketId) const;

    // Thất bại giữ nguyên trạng thái bãi (strong guarantee).
    // checkIn: hết chỗ -> LotFullError; xe đã trong bãi / dữ liệu sai -> InvalidDataError.
    // checkOut: vé không có hoặc đã đóng -> InvalidTicketError.
    std::string checkIn(VehicleType type, const std::string& plate,
                        const std::string& owner, TimePoint entry);
    Money checkOut(const std::string& ticketId, TimePoint exit);

    // Lịch sử vé đã hoàn tất để lưu file / nạp lại từ file.
    std::vector<Ticket> getCompletedTickets() const;
    // Chỉ nhận vé Completed, không trùng mã; hợp lệ toàn bộ mới thêm (all-or-nothing).
    void importHistory(std::vector<Ticket> completed);

    // HistoryFilter{} lấy tất cả vé; kết quả là bản sao.
    std::vector<Ticket> getHistory(const HistoryFilter& filter) const;
    std::size_t countActiveVehicles(VehicleType type) const;
    std::size_t countAvailableSlots(VehicleType type) const;
    std::size_t countDisabledSlots() const;
    // Tổng tiền vé Completed theo giờ ra trong [from, to); from >= to: InvalidDataError.
    Money getRevenue(TimePoint from, TimePoint to) const;
};

#endif // PARKING_PARKINGLOT_H
