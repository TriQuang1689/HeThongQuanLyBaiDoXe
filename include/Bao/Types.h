#ifndef TYPES_H
#define TYPES_H

enum class VehicleType {
    Motorbike,
    Car, 
    Truck
};

enum class TicketStatus {
    Active,
    Completed
};

enum class HistorySort {
    EntryTimeDescending,
    PaidAmountDescending
};

using Money = long long;

#endif
