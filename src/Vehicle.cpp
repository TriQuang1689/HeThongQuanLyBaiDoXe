#include <utility>
#include <cctype>
#include <string>

#include "Vehicle.h"
#include "Exceptions.h"

Vehicle::Vehicle(std::string plate, std::string owner)
    : licensePlate{normalizePlate(plate)}, ownerName{std::move(owner)} {}

std::string Vehicle::getLicensePlate() const {
    return licensePlate;
}

std::string Vehicle::getOwnerName() const {
    return ownerName;
}

//Chuẩn hóa biển số
std::string Vehicle::normalizePlate(const std::string& plate) {
    std::string s=plate;
    while (!s.empty() && isspace(s[0])) {
        s.erase(0,1);
    }
    for (std::size_t i=0; i<s.size(); i++) {
        if (s[i] >= '0' && s[i] <='9') {}
        else if (s[i] == ' ' || s[i] == '-' || s[i] == '.') {}
        else s[i]= toupper(s[i]);
    }
    while (!s.empty() && s[s.size() - 1] == ' ') {
        s.pop_back();
    }
    return s;
}

// Kiểm tra tên có hợp lệ không (yêu cầu ????)
bool Vehicle::isValidOwnerName(const std::string& name) {
    if (name.empty()) 
        return false;
    for (char c: name) {
        if ( c == ',' || c == '\n' || c == '\r')
            return false;
    }
    return true;
}