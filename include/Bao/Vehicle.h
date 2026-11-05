#infdef VEHICLE_H
#define VEHICLE_H

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Types.h"

class Vehicle {
    protected:
        std::string licesePlate;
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
