#include <utility>
#include <string>

#include "Types.h"
#include "Vehicle.h"

Vehicle::Vehicle(std::string plate, std::string owner)
    : licensePlate{std::move(plate)}, ownerName{std::move(owner)} {}

std::string Vehicle::getLicensePlate() const {
    return licensePlate;
}

std::string Vehicle::getOwnerName() const {
    return ownerName;
}