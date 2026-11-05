#ifndef VEHICLE_H
#define VEHICLE_H

#include <cstddef>
#include <string>

#include "Types.h"

class Vehicle {
    private:
        std::string licensePlate;
        std::string ownerName;
    public:
        Vehicle(std::string plate, std::string owner);
        std::string getLicensePlate() const;
        std::string getOwnerName() const;
        virtual VehicleType getType() const = 0;
        virtual Money getHourlyRate() const = 0;
        virtual ~Vehicle() = default;
};
#endif
