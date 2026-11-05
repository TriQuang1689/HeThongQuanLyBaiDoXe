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

    int readCommand();
    std::string readText(const std::string &prompt);
    VehicleType readVehicleType();
    HistoryFilter readHistoryFilter();
    HistorySort readHistorySort();
    TimePoint readTime(const std::string &prompt);
    bool confirm(const std::string &prompt);

    // ---- xuất ----
    void showMenu();
    void showResult(const std::string &message);
    void showError(const std::string &message);
    void showFee(Money amount, TimePoint exit);
    void showTicket(const Ticket &ticket);
    void showHistory(const std::vector<Ticket> &tickets);
    void showSlots(const std::vector<const ParkingSlot *> &slots);
    void showVehicles(const std::vector<const Vehicle *> &vehicles);
};

#endif // CONSOLEUI_HPP
