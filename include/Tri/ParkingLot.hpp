#ifndef PARKING_LOT_HPP
#define PARKING_LOT_HPP

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Types.hpp"
#include "Ticket.hpp"
#include "HistoryFilter.hpp"

// Các lớp chỉ được dùng qua con trỏ, tham chiếu
// hoặc khai báo kiểu trả về trong header này.
class Vehicle;
class ParkingSlot;
struct ParkingSnapshot;

class ParkingLot {
private:
    // Không sở hữu chỗ đỗ.
    // Các chỗ do ParkingApp quản lý vòng đời.
    std::vector<ParkingSlot*> slots;

    // Sở hữu các xe đang gửi.
    std::vector<std::unique_ptr<Vehicle>> activeVehicles;

    // Giữ cả vé đang gửi và vé đã hoàn tất.
    std::vector<Ticket> tickets;

    // Số dùng để sinh mã vé mới.
    unsigned long long nextTicketId{1};

    // Tìm chỗ đang hoạt động, chưa có xe và đúng loại.
    // Trả nullptr nếu không tìm thấy.
    ParkingSlot* findAvailableSlot(VehicleType type);

public:
    ParkingLot();
    ~ParkingLot();

    // Bãi có quyền sở hữu xe và nhiều liên kết nội bộ.
    // Không cho sao chép hoặc di chuyển đối tượng bãi.
    ParkingLot(const ParkingLot&) = delete;
    ParkingLot& operator=(const ParkingLot&) = delete;

    ParkingLot(ParkingLot&&) = delete;
    ParkingLot& operator=(ParkingLot&&) = delete;

    // Đăng ký và quản lý các chỗ do ParkingApp sở hữu.
    void registerSlot(ParkingSlot& slot);

    void unregisterSlot(const std::string& slotId);

    void changeSlotType(
        const std::string& slotId,
        VehicleType type
    );

    void setSlotEnabled(
        const std::string& slotId,
        bool enabled
    );

    // Trả nullptr nếu không tìm thấy.
    const ParkingSlot* findSlot(
        const std::string& slotId
    ) const;

    std::vector<const ParkingSlot*> getSlots() const;

    // Tra cứu xe và vé.
    // Các hàm find trả nullptr nếu không tìm thấy.
    const Vehicle* findVehicle(
        const std::string& plate
    ) const;

    std::vector<const Vehicle*> getActiveVehicles() const;

    const Ticket* findTicket(
        const std::string& ticketId
    ) const;

    const Ticket* findActiveTicket(
        const std::string& plate
    ) const;

    // Nhận xe vào bãi và trả về mã vé mới.
    std::string checkIn(
        VehicleType type,
        const std::string& plate,
        const std::string& owner,
        TimePoint entry
    );

    // Xem phí, không thay đổi trạng thái bãi.
    Money previewFee(
        const std::string& ticketId,
        TimePoint exit
    ) const;

    // Đóng vé, giải phóng chỗ và trả về tiền thu.
    Money checkOut(
        const std::string& ticketId,
        TimePoint exit
    );

    // Trả về các bản sao vé đã lọc và sắp xếp.
    std::vector<Ticket> getHistory(
        const HistoryFilter& filter,
        HistorySort order
    ) const;

    // Thống kê trạng thái hiện tại.
    std::size_t countActiveVehicles(
        VehicleType type
    ) const;

    std::size_t countAvailableSlots(
        VehicleType type
    ) const;

    std::size_t countDisabledSlots() const;

    // Thống kê theo khoảng thời gian [from, to).
    std::size_t countEntries(
        TimePoint from,
        TimePoint to
    ) const;

    std::size_t countExits(
        TimePoint from,
        TimePoint to
    ) const;

    Money getRevenue(
        TimePoint from,
        TimePoint to
    ) const;

    // Chuyển dữ liệu nghiệp vụ sang snapshot.
    // ParkingApp bổ sung thông tin do ứng dụng quản lý.
    ParkingSnapshot exportData() const;

    // Khôi phục xe và vé trên các chỗ đã được đăng ký.
    void restoreData(const ParkingSnapshot& snapshot);
};

#endif
