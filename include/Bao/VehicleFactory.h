#infdef VEHICLE_FACTORY_H
#define VEHICLE_FACTORY_H

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Types.h"
#include "Vehicle.h"
#include "Car.h"
#include "Motorbike.h"
#include "Truck.h"

class VehicleFactory {
    public:
        static std::unique_ptr<Vehicle> create(VehicleType type, std::string plate, std::string owner);
};

#endif
