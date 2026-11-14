#ifndef PARKING_MOTORBIKE_H
#define PARKING_MOTORBIKE_H

#include <string>
#include "Vehicle.h"

class Motorbike : public Vehicle {
public:
    Motorbike(std::string plate, std::string owner);
    VehicleType getType() const override;
    Money getHourlyRate() const override;
};

#endif // PARKING_MOTORBIKE_H
