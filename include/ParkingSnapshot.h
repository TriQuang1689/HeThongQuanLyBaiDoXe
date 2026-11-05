#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <set>

#include "Ticket.h"
#include "Types.h"

using namespace std;

struct VehicleRecord{
    string licensePlate;
    string ownerName;
    VehicleType type{};
};

struct ParkingSlotRecord{
    string slotId;
    VehicleType allowedType{};
    bool enabled{true};
};

struct PảkingSnapshot{
    int formatVersion{1};
    vector<ParkingSlotRecord> slots;
    vector<VehicleRecord> vehicles;
    vector<Ticket> tickets;
    unsigned long long nextTicketId{1};
    set<string> usedSlotIds;
};