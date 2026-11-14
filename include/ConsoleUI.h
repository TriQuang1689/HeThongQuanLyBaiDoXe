#ifndef PARKING_CONSOLEUI_H
#define PARKING_CONSOLEUI_H

#include <cstddef>
#include <string>
#include <vector>
#include "Types.h"
#include "Ticket.h"
#include "HistoryFilter.h"

class ParkingSlot;
class Vehicle;

class ConsoleUI {
public:
    void showMenu();
    int readCommand();
    std::string readText(const std::string& prompt);
    VehicleType readVehicleType();
    // Nhập YYYY-MM-DD HH:MM:SS, UTC+7; kiểm tra ngày/giờ thực sự hợp lệ.
    TimePoint readTime(const std::string& prompt);
    HistoryFilter readHistoryFilter();
    bool confirm(const std::string& prompt);

    void showResult(const std::string& message);
    void showError(const std::string& message);
    void showFee(Money amount, TimePoint exit);
    void showTicket(const Ticket& ticket);
    void showHistory(const std::vector<Ticket>& tickets);
    void showSlots(const std::vector<const ParkingSlot*>& slots);
    void showVehicle(const Vehicle& vehicle);
    void showCount(const std::string& label, std::size_t count);
    void showRevenue(Money amount);
};

#endif // PARKING_CONSOLEUI_H
