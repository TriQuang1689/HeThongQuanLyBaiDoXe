#ifndef MOTORBIKE_H
#define MOTORBIKE_H

#include <string>

#include "Types.h"
#include "Vehicle.h"

class Motorbike: public Vehicle {
    public:
        Motorbike(std::string plate, std::string owner);
        VehicleType getType() const override;
        Money getHourlyRate() const override;
};

#endif //MOTORBIKE_H
