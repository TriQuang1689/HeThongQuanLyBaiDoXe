#ifndef PARKING_CAR_H
#define PARKING_CAR_H

#include <string>
#include "Vehicle.h"

class Car : public Vehicle {
public:
    Car(std::string plate, std::string owner);
    VehicleType getType() const override;
    Money getHourlyRate() const override;
};

#endif // PARKING_CAR_H
