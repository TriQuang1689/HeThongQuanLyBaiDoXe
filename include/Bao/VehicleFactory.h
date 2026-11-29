#ifndef VEHICLE_FACTORY_H
#define VEHICLE_FACTORY_H

#include <string>
#include <memory>

#include "Types.h"
#include "Vehicle.h"

class VehicleFactory {
    public:
        std::unique_ptr<Vehicle> create(VehicleType type, std::string plate, std::string owner);
};

#endif //VEHICLE_FACTORY_H
