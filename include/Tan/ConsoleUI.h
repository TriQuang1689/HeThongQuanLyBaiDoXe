#ifndef CONSOLEUI_HPP
#define CONSOLEUI_HPP

#include <string>
#include <vector>

#include "Types.hpp"         // VehicleType, HistorySort, TimePoint, Money
#include "HistoryFilter.hpp" // HistoryFilter
#include "Ticket.hpp"

class ParkingSlot;
class Vehicle;

class ConsoleUI
{
public:
    // ----- Nhập -----

    int readCommand(); // đọc yêu cầu
    std::string readText(const std::string &prompt);
    VehicleType readVehicleType();                 // đọc loại xe
    HistoryFilter readHistoryFilter();             // đọc lịch sử
    HistorySort readHistorySort();                 // đọc lịch sử sắp xếp
    TimePoint readTime(const std::string &prompt); // đọc thời gian vào bãi đỗ xe
    bool confirm(const std::string &prompt);       // xác nhận xe đã vào bãi đỗ

    // ---- xuất ----
    void showMenu();                                                 // hiện Menu
    void showResult(const std::string &message);                     // hiện kết quả
    void showError(const std::string &message);                      // hiện lỗi
    void showFee(Money amount, TimePoint exit);                      // hiện số tiền phải thanh toán
    void showTicket(const Ticket &ticket);                           // hiện vé
    void showHistory(const std::vector<Ticket> &tickets);            // hiện lịch sử các vé
    void showSlots(const std::vector<const ParkingSlot *> &slots);   // hiện danh sách chỗ trong bãi đỗ xe
    void showVehicles(const std::vector<const Vehicle *> &vehicles); // hiện các loại xe đang có trong bãi đỗ xe
};

#endif // CONSOLEUI_HPP
