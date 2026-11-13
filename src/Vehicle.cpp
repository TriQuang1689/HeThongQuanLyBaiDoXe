#include <utility>
#include <cctype>

#include "Vehicle.h"
namespace {
    std::string chuanHoaBienSo(std::string &s) {
        if (s == "") throw InvalidDataError("Bien so nhap khong hop le!");
        while (s[0] == ' ') {s.erase(0,1);}
        if (s == "") throw InvalidDataError("Bien so nhap khong hop le!");
        for (std::size_t i=0; i<s.size(); i++) {
            if (s[i] >= '0' && s[i] <='9') continue;
            else if (s[i] == ' ' || s[i] == '-' || s[i] == '.') {
                s.erase(i,1);
                i--;
            }
            else s[i]= toupper(s[i]);
        }
        while (s[s.size()-1] == ' ') {s.erase(s.size()-1,1);}
        
        return s;
    }
    std::string chuanHoaTen(std::string &s) {
        if (s.empty()) throw InvalidDataError("Ten nhap khong hop le!");
        while (s[0] == ' ') {s.erase(0,1);}
        while (s[s.size()-1] == ' ') {s.erase(s.size()-1, 1);}
        return s;
    }
}

Vehicle::Vehicle(std::string plate, std::string owner)
    : licensePlate{std::move(chuanHoaBienSo(plate))}, ownerName{std::move(chuanHoaTen(owner))} {}

std::string Vehicle::getLicensePlate() const {
    return licensePlate;
}

std::string Vehicle::getOwnerName() const {
    return ownerName;
}

