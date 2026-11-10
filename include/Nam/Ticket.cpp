#include "Ticket.h"

Ticket::Ticket(std::string id, std::string plate, VehicleType type, 
    std::string slot, TimePoint entry, Money rate)
    : ticketId(std::move(id)), licensePlate(std::move(plate)), vehicleType(type),
      slotId(std::move(slot)), entryTime(entry), hourlyRate(rate), status(TicketStatus::Open)
{}

Ticket();
~Ticket();

string Ticket::getTicketId() const { return ticketId; }

string Ticket::getLicensePlate() const { return licensePlate; }

VehicleType Ticket::getVehicleType() const { return vehicleType; }

string Ticket::getSlotId() const { return slotId; }

TimePoint Ticket::getEntryTime() const { return entryTime; }

optional<TimePoint> Ticket::getExitTime() const { return exitTime; }

Money Ticket::getHourlyRate() const { return hourlyRate; }

optional<Money> Ticket::getPaidAmount() const { return paidAmount; }

TicketStatus Ticket::getStatus() const { return status; }

Money Ticket::calculateFee(TimePoint exitTime) const
{
    auto duration = std::chrono::duration_cast<std::chrono::hours>(exitTime - entryTime);
    return hourlyRate * duration.count();
}

void Ticket::close(TimePoint exitTime)
{
    this->exitTime = exitTime;
    paidAmount = calculateFee(exitTime);
    status = TicketStatus::Closed;
}
