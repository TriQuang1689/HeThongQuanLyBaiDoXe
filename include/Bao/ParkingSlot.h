#ifndef PARKING_SLOT_H
#define PARKING_SLOT_H

#include <cstddef>
#include <string>

#include "Types.h"
#include "Vehicle.h"

class ParkingSlot {
    private:
        std::string slotId;
        VehicleType allowedType;
        bool enabled;
        Vehicle* currentVehicle;
    public:
        ParkingSlot(std::string id, VehicleType type);
        std::string getSlotId() const;
        VehicleType getAllowedType() const;
        bool isEnabled() const;
        bool isAvailable() const;
        const Vehicle* getCurrentVehicle() const;
        bool canAccept(const Vehicle& vehicle) const;
        void assignVehicle(Vehicle& vehicle);
        void releaseVehicle();
        void setEnabled(bool value);
        void changeAllowedType(VehicleType type);
};

#endif