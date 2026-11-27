#pragma once

#include <string>
#include <optional>

#include "Types.h"

class Ticket
{
    std::string ticketId;
    std::string licensePlate;
    VehicleType vehicleType;
    std::string slotId;
    TimePoint entryTime;
    std::optional<TimePoint> exitTime;
    Money hourlyRate;
    Money fee = 0;
    bool closed = false;

public:
    Ticket(std::string id, std::string plate, VehicleType type, 
        std::string slot, TimePoint entry, Money rate);
    std::string getTicketId() const;
    std::string getLicensePlate() const;
    VehicleType getVehicleType() const;
    std::string getSlotId() const;
    TimePoint getEntryTime() const;
    std::optional<TimePoint> getExitTime() const;
    Money getHourlyRate() const;
    Money getFee() const;
    bool isClosed() const;
    void close(TimePoint exit, Money paidFee);
    
};
