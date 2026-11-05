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
    std::vector<std::unique_ptr<ParkingSlot>> ownedSlots;
    std::unique_ptr<ParkingLot> parkingLot;
    ConsoleUI ui;
    std::unique_ptr<IParkingStorage> storage;
    std::set<std::string>usedSlotIds;
    bool dirty;
    

    //----------

    void handleSlotManagement();
    void handleCheckIn();
    void handleCheckOut();
    void handleHistoryAndStatistics();

    //----------

    void addSlot(const std::string& id, VehicleType type);
    void removeSlot(const std::string& id);
    ParkingSnapshot makeSnapshot() const;
    void restoreSnapshot(const ParkingSnapshot &snapshot);
    void tryAutoSave();
    bool confirmDiscardChanges();

public:
    explicit ParkingApp(std::unique_ptr<IParkingStorage> storage);
    void run();
    void save();
    void load();
};

#endif // PARKINGAPP_HPP
