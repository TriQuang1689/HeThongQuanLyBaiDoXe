#infdef CAR_H
#define CAR_H

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Types.h"
#include "Vehicle.h"
#include "VehicleFactory.h"

class Car: public Vehicle {
    public:
        Car(std::string plate, std::string owner);
        std::string VehicleType getType() const override;
        Money getHourlyRate() const override;
};
#endif