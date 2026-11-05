#ifndef TRUCK_H
#define TRUCK_H

#include <cstddef>
#include <string>

#include "Types.h"
#include "Vehicle.h"

class Truck: public Vehicle {
    public:
        Truck(std::string plate, std::string owner);
        VehicleType getType() const override;
        Money getHourlyRate() const override;
};

#endif
