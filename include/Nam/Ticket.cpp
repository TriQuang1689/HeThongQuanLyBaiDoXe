#include "Ticket.h"

Ticket::Ticket(std::string id, std::string plate, string owner, VehicleType type, 
    std::string slot, TimePoint entry, Money rate)
    : ticketId(std::move(id)), licensePlate(std::move(plate)), ownerName(std::move(owner)),
    vehicleType(type), slotId(std::move(slot)), entryTime(entry), hourlyRate(rate) {}

string Ticket::getTicketId() const { return ticketId; }

string Ticket::getLicensePlate() const { return licensePlate; }

VehicleType Ticket::getVehicleType() const { return vehicleType; }

string Ticket::getSlotId() const { return slotId; }

TimePoint Ticket::getEntryTime() const { return entryTime; }

optional<TimePoint> Ticket::getExitTime() const { return exitTime; }

Money Ticket::getHourlyRate() const { return hourlyRate; }

Money Ticket::getFee() const { return fee;}

bool Ticket::isClosed() const { return closed;}

void Ticket::close(TimePoint exit, Money paidFee)
{
    if (closed) {
        throw InvalidTicketException("Ticket " + ticketId + " da duoc dong truoc do");
    }
    if (exit < entryTime) {
        throw InvalidTicketException("Thoi gian ra khong the truoc thoi gian vao");
    }

    exitTime = exit;
    fee = paidFee;
    closed = true;
}

