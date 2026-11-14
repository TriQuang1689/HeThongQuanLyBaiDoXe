#ifndef PARKING_PARKINGAPP_H
#define PARKING_PARKINGAPP_H

#include <memory>
#include <string>
#include <vector>
#include "Types.h"
#include "ConsoleUI.h"
#include "ParkingLot.h"
#include "ParkingSlot.h"
#include "IParkingStorage.h"
#include "ITicketStorage.h"

class ParkingApp {
private:
    // Thứ tự này bảo đảm parkingLot được hủy trước ownedSlots.
    std::vector<std::unique_ptr<ParkingSlot>> ownedSlots;
    std::unique_ptr<ParkingLot> parkingLot;
    ConsoleUI ui;
    std::unique_ptr<IParkingStorage> storage;       // cấu hình chỗ
    std::unique_ptr<ITicketStorage> ticketStorage;  // lịch sử vé (CSV)

    void handleSlotManagement();
    void handleCheckIn();
    void handleCheckOut();
    void handleHistory();
    void handleStatistics();

    // Gán quyền sở hữu và đăng ký chỗ; lỗi phải hoàn tác phần vừa thêm.
    void addSlot(const std::string& id, VehicleType type);
    // unregisterSlot trước, rồi mới hủy chỗ trong ownedSlots.
    void removeSlot(const std::string& id);

    // Chỉ nạp trước khi phát sinh vé; dựng cấu hình tạm rồi mới thay thế.
    void loadConfig();
    // Chỉ ghi slotId, allowedType, enabled; không tự động lưu mỗi thao tác.
    void saveConfig();

    // Nạp lịch sử khi khởi động; ghi lại (chỉ vé Completed) khi thoát phiên.
    void loadHistory();
    void saveHistory();

public:
    // Cả hai storage không được nullptr; tạo một ParkingLot mới trong constructor.
    ParkingApp(std::unique_ptr<IParkingStorage> storage,
               std::unique_ptr<ITicketStorage> ticketStorage);
    ParkingApp(const ParkingApp&) = delete;
    ParkingApp& operator=(const ParkingApp&) = delete;
    ParkingApp(ParkingApp&&) = delete;
    ParkingApp& operator=(ParkingApp&&) = delete;

    // Menu, điều phối, bắt exception theo const&, xác nhận thoát phiên.
    void run();
};

#endif // PARKING_PARKINGAPP_H
