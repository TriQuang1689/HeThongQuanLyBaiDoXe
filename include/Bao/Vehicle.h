#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>

#include "Types.h"

class Vehicle {
    private:
        std::string licensePlate;
        std::string ownerName;
    public:
        Vehicle(std::string plate, std::string owner);
        virtual ~Vehicle() = default;
        std::string getLicensePlate() const;
        std::string getOwnerName() const;
        virtual VehicleType getType() const = 0;
        virtual Money getHourlyRate() const = 0;
        static std::string normalizePlate(const std::string& plate);
        static bool isValidOwnerName(const std::string& name);
};
#endif //VEHICLE_H
