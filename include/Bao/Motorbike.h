#ifndef MOTORBIKE_H
#define MOTORBIKE_H

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Vehicle.h"
#include "Types.h"

class Motorbike: public Vehicle {
    public:
        Motorbike(std::string plate, std::string owner);
        VehicleType getType() const override;
        Money getHourlyRate() const override;
};

#endif