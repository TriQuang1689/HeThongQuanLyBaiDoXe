#ifndef PARKINGAPP_HPP
#define PARKINGAPP_HPP

#include <string>
#include <vector>

#include <memory>
#include <set>
#include <string>
#include <vector>
#include <utility>

#include "Types.hpp"
#include "ConsoleUI.hpp"
#include "ParkingLot.hpp"
#include "ParkingSlot.hpp"
#include "IParkingStorage.hpp"
#include "ParkingSnapshot.hpp"

class ParkingApp
{
private:
    std::vector<std::unique_ptr<ParkingSlot>> ownedSlots; // nơi sở hữu của các chỗ đỗ
    std::unique_ptr<ParkingLot> parkingLot;               // các nghiệp vụ chính
    ConsoleUI ui;                                         // giao diện console
    std::unique_ptr<IParkingStorage> storage;             // lưu trữ (đọc/ghi file)
    std::set<std::string> usedSlotIds;                    // id các chỗ đỗ đã dùng, tránh tạo chỗ bị trùng id
    bool dirty;                                           // true nếu dữ liệu đã thay đổi nhưng chưa lưu xuống file

    //----------

    void handleSlotManagement();       // quản lý chỗ đỗ (thêm/ xóa/ đổi lại/ bật tắt chỗ)
    void handleCheckIn();              // Nhận xe vào
    void handleCheckOut();             // CHo xe ra
    void handleHistoryAndStatistics(); // xem lịch sử và thống kê (số xe, lượt ra/ vào, doanh thu)

    //----------

    void addSlot(const std::string &id, VehicleType type); // Tạo chỗ mới
    void removeSlot(const std::string &id);                // XÓa chỗ đỗ
    ParkingSnapshot makeSnapshot() const;                  // đóng gói toàn bộ dữ liệu thành ParkingSnapshot để lưu
    void restoreSnapshot(const ParkingSnapshot &snapshot); // dựng lại chỗ đỗ và dữ liệu từ ParkingSnapshot đã đọc từ file
    void tryAutoSave();                                    // Tự lưu sau khi thay đổi dữ liệu, báo lỗi nếu lưu thất bại
    bool confirmDiscardChanges();                          // xác nhận lưu thay đổi hay không ( khi thoát/ tải lại)

public:
    explicit ParkingApp(std::unique_ptr<IParkingStorage> storage);
    void run();  // vòng lặp chính : hiện menu, đọc lệnh, gọi hàm, bắt và báo lỗi
    void save(); // lưu dữ liệu hiện tại xuống file
    void load(); // đọc dữ liệu từ file qua storage rồi khôi phục vào chương trình
};

#endif // PARKINGAPP_HPP
