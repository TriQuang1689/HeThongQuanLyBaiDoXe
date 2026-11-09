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
    std::optional<Money> paidAmount;
    TicketStatus status;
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
    std::optional<Money> getPaidAmount() const;
    TicketStatus getStatus() const;
    Money calculateFee(TimePoint exitTime) const;
    void close(TimePoint exitTime);

    // khoi phuc lai lich su cua ve
    static Ticket restore(
        std::string id,
        std::string plate,
        VehicleType type,
        std::string slot,
        TimePoint entry,
        Money rate,
        std::optional<TimePoint> exit,
        std::optional<Money> paid,
        TicketStatus status
    );
};
