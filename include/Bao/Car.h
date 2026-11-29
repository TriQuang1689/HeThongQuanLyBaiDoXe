#ifndef CAR_H
#define CAR_H

#include <string>

#include "Types.h"
#include "Vehicle.h"

class Car: public Vehicle {
    public:
        Car(std::string plate, std::string owner);
        VehicleType getType() const override;
        Money getHourlyRate() const override;
};

#endif //CAR_H
