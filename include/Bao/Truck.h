#infdef TRUCK_H
#define TRUCK_H

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Vehicle.h"
#include "Type.h"

class Truck: public Vehicle {
    public:
        Truck(std::string plate, std::string owner);
        VehicleType getType() const override;
        Money getHourlyRate() const override;
};

#endif