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

Money Ticket::getFee() const { return fee;}

bool isClosed() const { return closed;}

void close(TimePoint exit, Money paidFee) {}

