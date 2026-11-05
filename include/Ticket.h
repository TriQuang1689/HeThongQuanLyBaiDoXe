#pragma once;
#include <iostream>
#include <string>

using namespace std;

class Ticket
{
    string ticketId;
    string licensePlate;
    VehicleType vehicleType;
    string slotId;
    TimePoint entryTime;
    optional<TimePoint> exitTime;
    Money hourlyRate;
    optional<Money> paidAmount;
    TicketStatus status;
public:
    Ticket();
    Ticket(string id, string plate, VehicleType type, 
        string slot, TimePoint entry, Money rate);
    string getTicketId() const;
    string getLicensePlate() const;
    VehicleType getVehicleType() const;
    string getSlotId() const;
    TimePoint getEntryTime() const;
    optional<TimePoint> getExitTime() const;
    Money getHourlyRate() const;
    optional<Money> getPaidAmount() const;
    TicketStatus getStatus() const;
    Money caculateFee(TimePoint exitTime) const;
    void close(TimePoint exitTime);
};