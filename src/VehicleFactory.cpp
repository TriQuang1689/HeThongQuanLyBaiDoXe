#include <utility>
#include <string>

#include "Types.h"
#include "VehicleFactory.h"
#include "Motorbike.h"
#include "Car.h"
#include "Truck.h"

std::unique_ptr<Vehicle> VehicleFactory::create(VehicleType type, std::string plate, std::string owner) {
    switch(type) {
        case VehicleType::Motorbike: 
            return std::make_unique<Motorbike> (std::move(plate), std::move(owner));
        case VehicleType::Car:
            return std::make_unique<Car> (std::move(plate), std::move(owner));
        case VehicleType::Truck:
            return std::make_unique<Truck> (std::move(plate), std::move(owner));
        default:
            std::cout << "Loai xe khong hop le!";
            return nullptr;
    }
}