#include <utility>

#include "VehicleFactory.h"
#include "Motorbike.h"
#include "Car.h"
#include "Truck.h"
#include "Exceptions.h"

//Đăng ký xe mới
std::unique_ptr<Vehicle> VehicleFactory::create(VehicleType type, std::string plate, std::string owner) {
    switch(type) {
        case VehicleType::Motorbike: 
            return std::make_unique<Motorbike> (std::move(plate), std::move(owner));
        case VehicleType::Car:
            return std::make_unique<Car> (std::move(plate), std::move(owner));
        case VehicleType::Truck:
            return std::make_unique<Truck> (std::move(plate), std::move(owner));
        default: 
            throw InvalidDataError("Loai xe khong hop le!");
    }
}