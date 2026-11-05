#infdef VEHICLE_HPP
#define VEHICLE_HPP

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Types.hpp"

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
